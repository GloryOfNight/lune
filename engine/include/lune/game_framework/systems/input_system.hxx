#pragma once

#include "lune/core/event_subsystem.hxx"
#include "lune/lune.hxx"

#include "system.hxx"

#include <SDL3/SDL_events.h>
#include <map>
#include <memory>
#include <unordered_map>

namespace lune
{
	struct InputAction
	{
		union
		{
			SDL_Keycode mKey;
			uint8 mMouseButton;
		};

		enum Type : uint8
		{
			Key,
			Mouse
		} mType{};

		static InputAction makeKeyAction(SDL_Keycode key)
		{
			// clang-format off
			return InputAction
			{
				.mKey = key,
				.mType = Type::Key
			};
			// clang-format on
		}

		static InputAction makeMouseAction(uint8 mouseButton)
		{
			// clang-format off
			return InputAction
			{
				.mMouseButton = mouseButton,
				.mType = Type::Mouse
			};
			// clang-format on
		}
	};

	extern "C++" std::unordered_map<std::string, InputAction>& getInputActionMapConfig();

	class InputSystem : public SystemBase
	{
	public:
		struct KeyState
		{
			KeyState() = default;
			KeyState(SDL_KeyboardEvent event)
				: mEvent{event}
			{
			}

			SDL_KeyboardEvent mEvent{};
		};

		struct MouseButtonState
		{
			MouseButtonState() = default;
			MouseButtonState(SDL_MouseButtonEvent event)
				: mEvent{event}
			{
			}

			SDL_MouseButtonEvent mEvent{};
		};

		struct MouseMotionState
		{
			MouseMotionState() = default;
			MouseMotionState(SDL_MouseMotionEvent event)
				: mEvent{event}
			{
			}

			SDL_MouseMotionEvent mEvent{};
		};

		InputSystem();
		InputSystem(const InputSystem&) = delete;
		InputSystem(InputSystem&&) = delete;
		virtual ~InputSystem();

		virtual void update(class Scene* scene, double deltaTime) override;

		KeyState getKeyState(const SDL_Keycode key) const;
		MouseButtonState getMouseButtonState(uint8 button) const;
		MouseMotionState getMouseMotionState() const;

		void warpMouse(float x, float y);

		void setShowCursor(const bool state) const;

		void setWindowId(const uint32 windowId);
		uint32 getWindowId() const { return mWindowId; }

	protected:
		void onKeyEvent(const SDL_Event& event);
		void onMouseButtonEvent(const SDL_Event& event);
		void onMouseMotionEvent(const SDL_Event& event);

	private:
		std::vector<EventBindingHandle> mBindings{};

		std::map<SDL_Keycode, KeyState> mKeys{};

		std::map<uint8, MouseButtonState> mMouseButtons{};

		MouseMotionState mMouseMotionState{};

		uint32 mWindowId{};
	};
} // namespace lune