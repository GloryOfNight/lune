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
			enum Type : uint8
			{
				Unspecified,
				Key,
				Mouse
			};

			struct MouseEvent
			{
				SDL_MouseButtonEvent mMouseButton;
				SDL_MouseMotionEvent mMouseMotion;
			};

			std::string mName{};
			union
			{
				SDL_KeyboardEvent mKeyEvent;
				MouseEvent mMouseEvent;
			};
			Type mType{};
		};

		std::vector<InputAction> mActions{};
	};
} // namespace lune