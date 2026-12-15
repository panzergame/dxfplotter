include(FetchContent)

FetchContent_Declare(
  	googletest
  	GIT_REPOSITORY https://github.com/google/googletest.git
  	GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

find_package(Qt6 COMPONENTS REQUIRED
	Test
)

set(SRC
	arc.cpp
	assembler.cpp
	bulge.cpp
	dxfplotexporter.cpp
	dxfplotimporter.cpp
	exporterfixture.cpp
	exporterrenderer.cpp
	gcodeexporter.cpp
	path.cpp
	pathsettings.cpp
	pocketer.cpp
	polyline.cpp
	polylineutils.cpp
	serializer.cpp
	simulation.cpp
	task.cpp
	tooloperationdragknife.cpp
	tooloperationoffset.cpp
	tooloperationpocket.cpp
	utils.cpp
	verticalspeed.cpp

	exporterfixture.h
	polylineutils.h
)

if (WITH_ORTOOLS)
	list(APPEND SRC
		orderoptimizer.cpp
	)
endif()

add_module_library(qt-test qttest.cpp)
target_link_libraries(qt-test PUBLIC qt-core Qt6::Test)

add_executable(dxfplotter-test ${SRC} main.cpp)

target_include_directories(dxfplotter-test PRIVATE ${Qt5Test_INCLUDE_DIRS})
target_link_libraries(dxfplotter-test ${LINK_LIBRARIES} qt-test gtest_main)

enable_testing()
gtest_add_tests(TARGET dxfplotter-test)
