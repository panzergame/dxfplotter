add_subdirectory(settings)

qt_wrap_ui_module(UIC_HEADERS
	transform.ui
	mirror.ui
	setorigin.ui
)

add_custom_target(uic-dialogs DEPENDS ${UIC_HEADERS})
add_dependencies(uic-dialogs uic-dialogs-settings)
