#pragma once

#include <string>
#include <vector>

namespace lune
{
	struct Primitive
	{
		enum Topology : uint8
		{
			Points,
			Line,
			LineLoop,
			LineStrip,
			Triangles,
			TriangleStrip,
			TriangleFan
		};

		std::string primitiveName{};
		std::string materialName{};
		Topology topology{};
	};
	struct MeshComponent
	{
		std::vector<Primitive> primitives{};
	};
} // namespace lune