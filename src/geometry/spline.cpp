module;

#include <utility>

export module geometry.spline;

import qt.core;
import geometry.bezier;
import geometry.utils;

export namespace geometry
{

class Spline
{
private:
	Point2DList m_controlPoints;
	bool m_closed;

protected:
	const Point2DList& controlPoints() const { return m_controlPoints; }

	bool closed() const { return m_closed; }

public:
	explicit Spline(Point2DList&& points, bool closed)
		: m_controlPoints(points)
		, m_closed(closed)
	{
	}
};

}
