add_module_library(qt-core core.cpp)
target_link_libraries(qt-core PUBLIC Qt6::Core Qt6::Gui)

add_module_library(qt-widgets widgets.cpp)
target_link_libraries(qt-widgets PUBLIC qt-core Qt6::Widgets)

if (WITH_SIMULATION)
    add_module_library(qt-3d 3d.cpp)
    target_link_libraries(qt-widgets PUBLIC qt-core Qt6::3DCore Qt6::3DRender)
endif()