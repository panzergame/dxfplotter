module;

#include <fstream>
#include <cereal/archives/json.hpp>
#include <cereal/types/map.hpp>
#include <cereal/types/memory.hpp>
#include <cereal/types/optional.hpp>
#include <cereal/types/vector.hpp>

export module exporter.dxfplot.exporter;

import model.document;
import serializer.access;
import serializer.bulge;
import serializer.layer;
import serializer.toolpath;
import serializer.path;
import serializer.pathsettings;
import serializer.polyline;
import serializer.qvector2d;
import serializer.renderable;
import serializer.task;

export namespace exporter::dxfplot
{

class Exporter
{
public:
	explicit Exporter() = default;

	void operator()(const model::Document& document, std::ostream& output) const
	{
		Archive archive(output);
		save(archive, document);
	}

private:
	using Archive = cereal::JSONOutputArchive;

	void save(Archive& archive, const model::Document& document) const
	{
		archive(cereal::make_nvp("task", document.task()));
		archive(cereal::make_nvp("profile_name", document.profileConfig().name()));
		archive(cereal::make_nvp("tool_name", document.toolConfig().name()));
	}
};

}
