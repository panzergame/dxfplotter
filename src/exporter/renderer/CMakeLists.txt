set(SRC
	passesiterator.cpp
	renderer.cpp
)

add_module_library(exporter-renderer ${SRC})
target_link_libraries(exporter-renderer PUBLIC qt-core geometry model PRIVATE config)
