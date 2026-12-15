#pragma once

/* Q_OBJECT, Q_SIGNALS, emit... for units that import qt.core instead of including Qt. Modules
 * cannot export macros, and including <QObject> here would bring back every Qt declaration
 * for clang to merge with qt.core's.
 */

// Genuine includes of the std headers the generated .moc includes, so that its own includes
// are skipped instead of declaring std in the module purview.
#include <cstring>
#include <memory>

// qtmetamacros.h includes qglobal.h, which declares most of QtCore's foundations; its macro
// dependencies are included one by one instead.
#define QGLOBAL_H
#include <QtCore/qtconfigmacros.h>
#include <QtCore/qtcoreexports.h>
#include <QtCore/qsystemdetection.h>
#include <QtCore/qprocessordetection.h>
#include <QtCore/qcompilerdetection.h>
#include <QtCore/qtpreprocessorsupport.h>
#include <QtCore/qtclasshelpermacros.h>
#include <QtCore/qtmetamacros.h>
#undef QGLOBAL_H

/* The generated .moc is included in the module purview: its Qt includes (as of Qt 6.10) must
 * not declare anything there, the declarations come from qt.core. A Qt upgrade adding one shows
 * up as "declaration of X in module Y follows declaration in the global module".
 */
#define QMETATYPE_H
#define QTMOCHELPERS_H
#define QXPTYPE_TRAITS_H
