#pragma once

/* qDebug() and friends for units that import qt.core: qlogging.h defines them next to
 * declarations. Same expansion as qlogging.h, QMessageLogger comes from qt.core.
 */
#if defined(QT_MESSAGELOGCONTEXT) || (!defined(QT_NO_MESSAGELOGCONTEXT) && !defined(QT_NO_DEBUG))
#define QT_MESSAGELOG_FILE static_cast<const char*>(__FILE__)
#define QT_MESSAGELOG_LINE __LINE__
#define QT_MESSAGELOG_FUNC static_cast<const char*>(__PRETTY_FUNCTION__)
#else
#define QT_MESSAGELOG_FILE nullptr
#define QT_MESSAGELOG_LINE 0
#define QT_MESSAGELOG_FUNC nullptr
#endif

#define qDebug QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC).debug
#define qInfo QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC).info
#define qWarning QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC).warning
#define qCritical QMessageLogger(QT_MESSAGELOG_FILE, QT_MESSAGELOG_LINE, QT_MESSAGELOG_FUNC).critical
