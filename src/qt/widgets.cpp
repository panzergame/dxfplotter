module;

#include <QtCore/QItemSelectionModel>
#include <QtCore/QModelIndex>
#include <QtCore/QTimer>
#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QActionGroup>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QIcon>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QPen>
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
#include <QtWidgets/QStyleOptionGraphicsItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

/* Same rationale as qt.core: QtWidgets is included textually only here. Units that need moc
 * (Q_OBJECT) still include Qt themselves. uic headers are generated without includes nor Qt
 * namespace macros (uic -n --no-qt-namespace), so units include them in their purview after
 * importing this module.
 */
export module qt.widgets;
export import qt.core;

export
{
	using ::QAbstractButton;
	using ::QAbstractItemView;
	using ::QAction;
	using ::QActionGroup;
	using ::QApplication;
	using ::QBrush;
	using ::QButtonGroup;
	using ::QCheckBox;
	using ::QColor;
	using ::QComboBox;
	using ::QCoreApplication;
	using ::QDialog;
	using ::QDialogButtonBox;
	using ::QDoubleSpinBox;
	using ::QFileDialog;
	using ::QFormLayout;
	using ::QFrame;
	using ::QGraphicsItem;
	using ::QGridLayout;
	using ::QGroupBox;
	using ::QHBoxLayout;
	using ::QHeaderView;
	using ::QIcon;
	using ::QInputDialog;
	using ::QItemSelectionModel;
	using ::QLabel;
	using ::QLayout;
	using ::QLayoutItem;
	using ::QLineEdit;
	using ::QMainWindow;
	using ::QMenu;
	using ::QMenuBar;
	using ::QMessageBox;
	using ::QMetaObject;
	using ::QModelIndex;
	using ::QModelIndexList;
	using ::QPainter;
	using ::QPainterPath;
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
	using ::QStyleOptionGraphicsItem;
	using ::QTabWidget;
	using ::QTimer;
	using ::QToolBar;
	using ::QTreeView;
	using ::QVariant;
	using ::QVBoxLayout;
	using ::QWidget;
	using ::qOverload;
	// QFlags operators from Q_DECLARE_OPERATORS_FOR_FLAGS are free functions in the global namespace.
	using ::operator|;
	using ::operator&;
}

export namespace Qt
{
	using enum Qt::AlignmentFlag;
	using enum Qt::LayoutDirection;
	using enum Qt::Orientation;
	using enum Qt::ToolBarArea;
	using Qt::AlignmentFlag;
	using Qt::Alignment;
	using Qt::LayoutDirection;
	using Qt::Orientation;
	using Qt::ToolBarArea;
	// Q_DECLARE_OPERATORS_FOR_FLAGS inside namespace Qt, only reached by ADL once exported.
	using Qt::operator|;
	using Qt::operator&;
}
