#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <vector>

import qt.core;
import geometry.orderoptimizer;

using Node = geometry::OrderOptimizer::Node;
using NodesPerGroup = geometry::OrderOptimizer::NodesPerGroup;

namespace
{

constexpr QVector2D home(0.0f, 0.0f);

int countNodes(const NodesPerGroup& groups)
{
	int nbNodes = 0;
	for (const Node::List& nodes : groups) {
		nbNodes += nodes.size();
	}
	return nbNodes;
}

std::vector<QVector2D> positionById(const NodesPerGroup& groups)
{
	std::vector<QVector2D> positions(countNodes(groups));
	for (const Node::List& nodes : groups) {
		for (const Node& node : nodes) {
			positions[node.id] = node.position;
		}
	}
	return positions;
}

std::vector<int> groupById(const NodesPerGroup& groups)
{
	std::vector<int> groupIds(countNodes(groups));
	for (int groupId = 0, nbGroup = groups.size(); groupId < nbGroup; ++groupId) {
		for (const Node& node : groups[groupId]) {
			groupIds[node.id] = groupId;
		}
	}
	return groupIds;
}

// Same metric as the optimizer: closed tour from and to home, squared distances.
double tourCost(const std::vector<QVector2D>& positions, const std::vector<int>& order)
{
	double cost = 0.0;
	QVector2D previous = home;
	for (int id : order) {
		cost += (positions[id] - previous).lengthSquared();
		previous = positions[id];
	}
	cost += (home - previous).lengthSquared();
	return cost;
}

double bruteForceOptimalCost(const NodesPerGroup& groups)
{
	const std::vector<QVector2D> positions = positionById(groups);

	std::vector<std::vector<int>> idsPerGroup;
	for (const Node::List& nodes : groups) {
		std::vector<int> ids;
		for (const Node& node : nodes) {
			ids.push_back(node.id);
		}
		std::ranges::sort(ids);
		idsPerGroup.push_back(ids);
	}

	double bestCost = std::numeric_limits<double>::max();

	// Odometer over the permutations of every group, groups staying in sequence.
	while (true) {
		std::vector<int> order;
		for (const std::vector<int>& ids : idsPerGroup) {
			order.insert(order.end(), ids.begin(), ids.end());
		}
		bestCost = std::min(bestCost, tourCost(positions, order));

		int groupId = 0;
		const int nbGroup = idsPerGroup.size();
		while (groupId < nbGroup && !std::ranges::next_permutation(idsPerGroup[groupId]).found) {
			++groupId;
		}
		if (groupId == nbGroup) {
			break;
		}
	}

	return bestCost;
}

// Integer coordinates keep squared distances exact, so ties are not broken by rounding.
NodesPerGroup randomGroups(unsigned int seed, const std::vector<int>& groupSizes)
{
	std::mt19937 generator(seed);
	std::uniform_int_distribution<int> coordinate(-20, 20);

	NodesPerGroup groups;
	int id = 0;
	for (int size : groupSizes) {
		Node::List nodes;
		for (int i = 0; i < size; ++i) {
			nodes.push_back({ {}, id++, QVector2D(coordinate(generator), coordinate(generator)) });
		}
		groups.push_back(nodes);
	}

	// Ids must not follow group order, otherwise identity order would trivially respect groups.
	std::vector<int> shuffledIds(id);
	std::iota(shuffledIds.begin(), shuffledIds.end(), 0);
	std::ranges::shuffle(shuffledIds, generator);
	for (Node::List& nodes : groups) {
		for (Node& node : nodes) {
			node.id = shuffledIds[node.id];
		}
	}

	return groups;
}

void expectPermutation(const std::vector<int>& order, int nbNodes)
{
	ASSERT_EQ(order.size(), nbNodes);

	std::vector<int> sorted = order;
	std::ranges::sort(sorted);
	for (int i = 0; i < nbNodes; ++i) {
		EXPECT_EQ(sorted[i], i);
	}
}

void expectGroupsInSequence(const NodesPerGroup& groups, const std::vector<int>& order)
{
	const std::vector<int> groupIds = groupById(groups);
	for (int i = 1, size = order.size(); i < size; ++i) {
		EXPECT_LE(groupIds[order[i - 1]], groupIds[order[i]]);
	}
}

std::vector<int> optimize(const NodesPerGroup& groups)
{
	const std::optional<std::vector<int>> order = geometry::OrderOptimizer::optimize(groups, countNodes(groups));
	EXPECT_TRUE(order);
	return order.value_or(std::vector<int>());
}

}

TEST(OrderOptimizer, shouldRespectGroups)
{
	const NodesPerGroup groups = {
		{
			{{}, 1, {1, 4}},
			{{}, 3, {1, 2}},
			{{}, 2, {2, 3}}
		},
		{
			{{}, 0, {4, 1}},
			{{}, 5, {5, 3}}
		},
		{
			{{}, 4, {2, 2}}
		}
	};

	const std::vector<int> order = optimize(groups);

	expectPermutation(order, 6);
	expectGroupsInSequence(groups, order);
}

TEST(OrderOptimizer, shouldOrderSingleGroup)
{
	const NodesPerGroup groups = {
		{
			{{}, 0, {1, 4}},
			{{}, 1, {1, 2}},
			{{}, 2, {2, 3}},
			{{}, 3, {4, 1}}
		}
	};

	const std::vector<int> order = optimize(groups);

	expectPermutation(order, 4);
	EXPECT_DOUBLE_EQ(tourCost(positionById(groups), order), bruteForceOptimalCost(groups));
}

TEST(OrderOptimizer, shouldReturnSingleNode)
{
	const NodesPerGroup groups = {
		{
			{{}, 0, {3, 7}}
		}
	};

	EXPECT_EQ(optimize(groups), std::vector<int>({ 0 }));
}

TEST(OrderOptimizer, shouldZigZagCollinearPoints)
{
	const NodesPerGroup groups = {
		{
			{{}, 0, {3, 0}},
			{{}, 1, {5, 0}},
			{{}, 2, {1, 0}},
			{{}, 3, {4, 0}},
			{{}, 4, {2, 0}}
		}
	};

	const std::vector<int> order = optimize(groups);

	/* Squared distances favour short hops over the long way back home: going out on x = 1, 3, 5
	 * and back on x = 4, 2 costs 18, while following x = 1..5 in sequence costs 30.
	 * A closed tour has the same cost in both directions.
	 */
	const std::vector<int> forward = { 2, 0, 1, 3, 4 };
	const std::vector<int> backward = { 4, 3, 1, 0, 2 };
	EXPECT_TRUE(order == forward || order == backward) << ::testing::PrintToString(order);
}

TEST(OrderOptimizer, shouldFindOptimalOrderInSingleGroup)
{
	for (unsigned int seed = 0; seed < 10; ++seed) {
		for (int size = 3; size <= 7; ++size) {
			const NodesPerGroup groups = randomGroups(seed, { size });

			const std::vector<int> order = optimize(groups);

			expectPermutation(order, size);
			EXPECT_DOUBLE_EQ(tourCost(positionById(groups), order), bruteForceOptimalCost(groups))
				<< "seed " << seed << " size " << size;
		}
	}
}

TEST(OrderOptimizer, shouldFindOptimalOrderAcrossGroups)
{
	const std::vector<std::vector<int>> groupSizesCases = {
		{ 2, 2 },
		{ 3, 1, 3 },
		{ 1, 4, 2 },
		{ 3, 3, 2 }
	};

	for (unsigned int seed = 0; seed < 10; ++seed) {
		for (const std::vector<int>& groupSizes : groupSizesCases) {
			const NodesPerGroup groups = randomGroups(seed, groupSizes);
			const int nbNodes = countNodes(groups);

			const std::vector<int> order = optimize(groups);

			expectPermutation(order, nbNodes);
			expectGroupsInSequence(groups, order);
			EXPECT_DOUBLE_EQ(tourCost(positionById(groups), order), bruteForceOptimalCost(groups))
				<< "seed " << seed << " groups " << ::testing::PrintToString(groupSizes);
		}
	}
}
