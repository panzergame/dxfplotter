module;

// Module-qualified: linking Qt6::Gui puts QtGui after Qt3DCore in the include path, where a bare
// <QTransform> resolves to Qt3DCore::QTransform.
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QRectF>
#include <QtGui/QTransform>
#include <QtGui/QVector2D>
#include <QtGui/QVector3D>
#include <QtCore/QtMath>

/* Qt is included textually only here. A unit that both includes a Qt header and imports a
 * module whose BMI already holds it has clang merge every redeclaration and re-serialize
 * them into its own BMI, which costs tens of seconds per unit. Units that do not need Qt
 * macros import this module instead.
 */
export module qt.core;

export
{
	using ::QDebug;
	using ::QMessageLogger;
	using ::QObject;
	using ::QPointF;
	using ::QRectF;
	using ::QString;
	using ::QTransform;
	using ::QVector2D;
	using ::QVector3D;
	using ::qDegreesToRadians;
	// Free operator<< overloads (e.g. QDebug << QVector2D) are not hidden friends, exporting
	// them keeps them found if unreferenced global module fragment declarations get discarded
	// (-fmodules-reduced-bmi).
	using ::operator<<;
	using ::operator+;
}
