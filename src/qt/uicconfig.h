#pragma once

// Macro-only headers: QT_CONFIG() used by uic output. Modules cannot export macros, and these
// headers declare nothing, so including them adds nothing for clang to merge with qt.widgets.
#include <QtCore/qtconfigmacros.h>
#include <QtWidgets/qtwidgets-config.h>
