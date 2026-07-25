#pragma once

#include <string>
#include <vector>

namespace lune
{
	class InputComponent
	{
	public:
		struct InputAction
		{
			std::string name{};
			bool active{};
		};

		std::vector<InputAction> actions{};
	};
} // namespace lune