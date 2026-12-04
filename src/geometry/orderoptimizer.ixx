module;

#include <optional>
#include <vector>

export module geometry.orderoptimizer;

import qt.core;

import common.aggregable;

export namespace geometry
{

class OrderOptimizer
{
public:
	struct Node : common::Aggregable<Node>
	{
		int id;
		QVector2D position;

		inline bool operator==(const Node& other) const { return id == other.id; }
	};

	using NodesPerGroup = std::vector<Node::List>;

	static std::optional<std::vector<int>> optimize(const NodesPerGroup& nodesPerGroup, int nbNodes);
};

}
