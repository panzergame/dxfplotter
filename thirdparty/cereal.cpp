module;

#include <cereal/archives/json.hpp>
#include <cereal/cereal.hpp>
#include <cereal/types/map.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/memory.hpp>
#include <cereal/types/optional.hpp>

export module cereal;

export namespace cereal
{
using ::cereal::base_class;
using ::cereal::epilogue;
using ::cereal::JSONInputArchive;
using ::cereal::JSONOutputArchive;
using ::cereal::load;
using ::cereal::load_minimal;
using ::cereal::make_nvp;
using ::cereal::prologue;
using ::cereal::save;
using ::cereal::save_minimal;
using ::cereal::serialize;
}