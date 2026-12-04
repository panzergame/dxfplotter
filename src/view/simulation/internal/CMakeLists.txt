set(SRC
	scene.cpp
	toolpath.cpp
	tool.cpp
	viewport.cpp
)

add_module_library(view-simulation-internal ${SRC})
target_link_libraries(view-simulation-internal qt-3d qt-widgets common geometry model model-application)