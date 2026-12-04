set(SRC
	qvector2d.cpp
	bulge.cpp
	polyline.cpp
	renderable.cpp
	pathsettings.cpp
	toolpolyline.cpp
	toolpath.cpp
	path.cpp
	layer.cpp
	task.cpp
)

add_module_library(serializer ${SRC})
target_link_libraries(serializer PUBLIC qt-core geometry model PRIVATE serializer_access cereal_module)

add_module_library(serializer_access access.cpp)
target_link_libraries(serializer_access PRIVATE cereal_module)
