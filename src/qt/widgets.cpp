module;

#include <QtCore/QAbstractItemModel>
#include <QtCore/QAbstractListModel>
#include <QtCore/QCommandLineOption>
#include <QtCore/QCommandLineParser>
#include <QtCore/QItemSelectionModel>
#include <QtCore/QModelIndex>
#include <QtCore/QTimer>
#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QActionGroup>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QIcon>
#include <QtGui/QKeyEvent>
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QPainterPathStroker>
#include <QtGui/QPalette>
#include <QtGui/QPen>
#include <QtGui/QWheelEvent>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QAbstractItemView>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGraphicsItem>
#include <QtWidgets/QGraphicsItemGroup>
#include <QtWidgets/QGraphicsPathItem>
#include <QtWidgets/QGraphicsScene>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLayout>
#include <QtWidgets/QLayoutItem>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QStyle>
#include <QtWidgets/QStyleFactory>
#include <QtWidgets/QStyleOptionGraphicsItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

/* Same rationale as qt.core: QtWidgets is included textually only here. Q_OBJECT units get their
 * macros from qt/mocmacros.h. uic headers are generated without includes nor Qt namespace macros
 * (qt_wrap_ui_module), so units include them in their purview after importing this module.
 */
export module qt.widgets;
export import qt.core;

export {
	using ::QAbstractButton;
	using ::QAbstractGraphicsShapeItem;
	using ::QAbstractItemModel;
	using ::QAbstractItemView;
	using ::QAbstractListModel;
	using ::QAction;
	using ::QActionGroup;
	using ::QApplication;
	using ::QBrush;
	using ::QButtonGroup;
	using ::QCheckBox;
	using ::QColor;
	using ::QComboBox;
	using ::QCommandLineOption;
	using ::QCommandLineParser;
	using ::QCoreApplication;
	using ::QDialog;
	using ::QDialogButtonBox;
	using ::QDoubleSpinBox;
	using ::QEvent;
	using ::QFileDialog;
	using ::QFormLayout;
	using ::QFrame;
	using ::QGraphicsItem;
	using ::QGraphicsItemGroup;
	using ::QGraphicsPathItem;
	using ::QGraphicsScene;
	using ::QGraphicsView;
	using ::QGridLayout;
	using ::QGroupBox;
	using ::QHBoxLayout;
	using ::QHeaderView;
	using ::QIcon;
	using ::QInputDialog;
	using ::QItemSelection;
	using ::QItemSelectionModel;
	using ::QKeyEvent;
	using ::QLabel;
	using ::QLayout;
	using ::QLayoutItem;
	using ::QLineEdit;
	using ::QList;
	using ::QMainWindow;
	using ::QMenu;
	using ::QMenuBar;
	using ::QMessageBox;
	using ::QMetaObject;
	using ::QModelIndex;
	using ::QModelIndexList;
	using ::QMouseEvent;
	using ::qOverload;
	using ::QPainter;
	using ::QPainterPath;
	using ::QPainterPathStroker;
	using ::QPalette;
	using ::QPen;
	using ::QPoint;
	using ::QPushButton;
	using ::QRect;
	using ::QSize;
	using ::QSizePolicy;
	using ::QSpinBox;
	using ::QSplitter;
	using ::QStackedWidget;
	using ::QStatusBar;
	using ::QStyle;
	using ::QStyleFactory;
	using ::QStyleOptionGraphicsItem;
	using ::QTabWidget;
	using ::QTimer;
	using ::QToolBar;
	using ::QTreeView;
	using ::QVariant;
	using ::QVBoxLayout;
	using ::QWheelEvent;
	using ::QWidget;
	// QFlags operators from Q_DECLARE_OPERATORS_FOR_FLAGS are free functions in the global namespace.
	using ::operator|;
	using ::operator&;
	// Same as qt.core, for the operator<< overloads declared by headers included only here
	// (e.g. QDebug << QItemSelectionRange, needed by QMetaType for QItemSelection signals).
	using ::operator<<;
}

export namespace Qt
{
using enum Qt::AlignmentFlag;
using enum Qt::AspectRatioMode;
using enum Qt::GlobalColor;
using enum Qt::ItemDataRole;
using enum Qt::ItemFlag;
using enum Qt::ItemSelectionOperation;
using enum Qt::Key;
using enum Qt::KeyboardModifier;
using enum Qt::LayoutDirection;
using enum Qt::MouseButton;
using enum Qt::Orientation;
using enum Qt::PenCapStyle;
using enum Qt::PenJoinStyle;
using enum Qt::PenStyle;
using enum Qt::ScrollBarPolicy;
using enum Qt::ToolBarArea;
using Qt::Alignment;
using Qt::AlignmentFlag;
using Qt::AspectRatioMode;
using Qt::GlobalColor;
using Qt::ItemDataRole;
using Qt::ItemFlag;
using Qt::ItemFlags;
using Qt::ItemSelectionOperation;
using Qt::Key;
using Qt::KeyboardModifier;
using Qt::KeyboardModifiers;
using Qt::LayoutDirection;
using Qt::MouseButton;
using Qt::MouseButtons;
using Qt::Orientation;
using Qt::PenCapStyle;
using Qt::PenJoinStyle;
using Qt::PenStyle;
using Qt::ScrollBarPolicy;
using Qt::ToolBarArea;
// Q_DECLARE_OPERATORS_FOR_FLAGS inside namespace Qt, only reached by ADL once exported.
using Qt::operator|;
using Qt::operator&;
}
