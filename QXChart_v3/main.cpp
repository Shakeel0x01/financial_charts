#include "BaseChart.h"

#include <QtWidgets/QApplication>
#include "utils.h"


extern "C"
{
	__declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
}

int main(int argc, char **argv)
{
	QSurfaceFormat fmt;
	// 4x MSAA
	fmt.setSamples(16);
	fmt.setVersion(3, 3);
	fmt.setProfile(QSurfaceFormat::CoreProfile);
	QSurfaceFormat::setDefaultFormat(fmt);

	std::string dataPath;
	if (argc > 1)
	{
		dataPath = argv[1];
	}
	else
	{
		std::cout << "Usage: " << argv[0] << " <data_path>" << std::endl;
		exit(1);
	}

	//QApplication app(argc, argv);
	//auto data = BaseChart::readJsonFromFile(dataPath);
	//auto timeframe = BaseChart::readTimeframeFromJson(dataPath);
	//BaseChart ch(timeframe, data, 144);
	QApplication app(argc, argv);
	BaseChart ch(dataPath, 144);
	ch.show();
	return app.exec();
}

