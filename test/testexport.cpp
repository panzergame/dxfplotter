
import qt.widgets;
import model.application;

int main(int argc, char *argv[])
{
	QApplication qapp(argc, argv);
	qapp.setApplicationName("dxfplotter");

	model::Application app;
	app.loadFileFromCmd(argv[1]);

	app.saveToGcode("");
}
