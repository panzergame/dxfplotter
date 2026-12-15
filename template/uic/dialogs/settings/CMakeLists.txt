qt_wrap_ui_module(UIC_HEADERS
	group.ui
	list.ui
	settings.ui
)

add_custom_target(uic-dialogs-settings DEPENDS ${UIC_HEADERS})
