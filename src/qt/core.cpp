module;

#include <cstring>

// Module-qualified: linking Qt6::Gui puts QtGui after Qt3DCore in the include path, where a bare
// <QTransform> resolves to Qt3DCore::QTransform.
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QMimeDatabase>
#include <QtCore/QObject>
#include <QtCore/QRectF>
#include <QtCore/QStandardPaths>
#include <QtCore/qmetatype.h>
#include <QtCore/qtmochelpers.h>
#include <QtGui/QTransform>
#include <QtGui/QVector2D>
#include <QtGui/QVector3D>
#include <QtGui/QColor>
#include <QtCore/QtMath>

/* Qt is included textually only here. A unit that both includes a Qt header and imports a
 * module whose BMI already holds it has clang merge every redeclaration and re-serialize
 * them into its own BMI, which costs tens of seconds per unit. Units that do not need Qt
 * macros import this module instead; Q_OBJECT units get their macros from qt/mocmacros.h.
 */
export module qt.core;

export {
	using ::QByteArray;
	using ::QColor;
	using ::QDebug;
	using ::qDegreesToRadians;
	using ::QDir;
	using ::QFileInfo;
	using ::QJsonArray;
	using ::QJsonDocument;
	using ::QJsonObject;
	using ::QJsonValue;
	using ::QMessageLogger;
	using ::QMetaObject;
	using ::QMetaType;
	using ::QMimeDatabase;
	using ::QMimeType;
	using ::QObject;
	using ::QPointF;
	using ::qRadiansToDegrees;
	using ::QRectF;
	using ::QStandardPaths;
	using ::QString;
	using ::QTransform;
	using ::QVector2D;
	using ::QVector3D;
	// Free operator<< overloads (e.g. QDebug << QVector2D) are not hidden friends, exporting
	// them keeps them found if unreferenced global module fragment declarations get discarded
	// (-fmodules-reduced-bmi).
	using ::operator<<;
	using ::operator+;
	// Used by moc generated qt_metacast.
	using ::strcmp;
}

// Names referenced by moc generated code, included in the purview of Q_OBJECT units.
export namespace QtMocConstants
{
using QtMocConstants::OutputRevision;
using enum QtMocConstants::PropertyFlags;
using enum QtMocConstants::MethodFlags;
using enum QtMocConstants::MetaObjectFlag;
using enum QtMocConstants::MetaDataFlags;
using enum QtMocConstants::EnumFlags;
using QtMocConstants::DefaultPropertyFlags;
using QtMocConstants::EnumFlags;
using QtMocConstants::MetaDataFlags;
using QtMocConstants::MetaObjectFlag;
using QtMocConstants::MethodFlags;
using QtMocConstants::PropertyFlags;
}

export namespace QtMocHelpers
{
using QtMocHelpers::EnumData;
using QtMocHelpers::indexOfMethod;
using QtMocHelpers::metaObjectData;
using QtMocHelpers::MethodData;
using QtMocHelpers::PropertyData;
using QtMocHelpers::setProperty;
using QtMocHelpers::SignalData;
using QtMocHelpers::SlotData;
using QtMocHelpers::StringRefStorage;
using QtMocHelpers::UintData;
}

export namespace Qt
{
using ::Qt::Uninitialized;
}
