module;

#include <QtTest/QSignalSpy>

// QtTest counterpart of src/qt modules: test units import it instead of including Qt.
export module qt.test;
export import qt.core;

export
{
	using ::QSignalSpy;
}
