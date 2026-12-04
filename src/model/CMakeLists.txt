add_subdirectory(application)

set(SRC
	pathsettings.cpp
	renderable.cpp
	toolpath.cpp
	path.cpp
	layer.cpp
	task.cpp
	document.cpp
	documenthistory.cpp
	pathgroupsettings.cpp
)

add_module_library(model ${SRC})
target_link_libraries(model PUBLIC qt-core geometry geometry-tooloperation common PRIVATE config geometry-filter)
