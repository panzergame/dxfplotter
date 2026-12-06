module;

#include <qt/uicconfig.h>

export module view.dialogs.settings.list;
import qt.widgets;

#include "uic/dialogs/settings/ui_list.h"

export namespace view::settings
{

class List : public QGroupBox, private Ui::List
{
public:
	template<class Node>
	explicit List(Node& node)
	{
		setupUi(this);

		setTitle(QString::fromStdString(node.name()));
	}
};

}
