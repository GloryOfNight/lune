#include "lune/game_framework/systems/input_system.hxx"

#include "lune/core/engine.hxx"
#include "lune/game_framework/components/input.hxx"
#include "lune/game_framework/scene.hxx"

std::unordered_map<std::string, lune::UniqueInputActionCondition>& lune::getInputActionMapConfig()
{
	static std::unordered_map<std::string, UniqueInputActionCondition> config{};
	return config;
}

lune::InputSystem::InputSystem()
	: SystemBase()
{
	auto eventSubsystem = Engine::get()->findSubsystem<EventSubsystem>();
	mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_KEY_DOWN, this, &InputSystem::onKeyEvent));
	mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_KEY_UP, this, &InputSystem::onKeyEvent));
	mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_MOUSE_BUTTON_DOWN, this, &InputSystem::onMouseButtonEvent));
	mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_MOUSE_BUTTON_UP, this, &InputSystem::onMouseButtonEvent));
	mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_MOUSE_MOTION, this, &InputSystem::onMouseMotionEvent));
	//mBindings.push_back(eventSubsystem->addEventBindingMem(SDL_EVENT_MOUSE_WHEEL, this, &InputSystem::onMouseButtonEvent));

	// temp; need propert input config map
	auto& inputConfig = getInputActionMapConfig();
	inputConfig.emplace("move_front", InputAction::makeKeyAction(SDLK_W));
	inputConfig.emplace("move_back", InputAction::makeKeyAction(SDLK_S));
	inputConfig.emplace("move_left", InputAction::makeKeyAction(SDLK_A));
	inputConfig.emplace("move_right", InputAction::makeKeyAction(SDLK_D));
	inputConfig.emplace("move_up", InputAction::makeKeyAction(SDLK_SPACE));
	inputConfig.emplace("move_down", InputAction::makeKeyAction(SDLK_LCTRL));
	inputConfig.emplace("roll_left", InputAction::makeKeyAction(SDLK_Q));
	inputConfig.emplace("roll_right", InputAction::makeKeyAction(SDLK_E));
	inputConfig.emplace("yaw_left", InputAction::makeKeyAction(SDLK_LEFT));
	inputConfig.emplace("yaw_right", InputAction::makeKeyAction(SDLK_RIGHT));
	inputConfig.emplace("pitch_up", InputAction::makeKeyAction(SDLK_UP));
	inputConfig.emplace("pitch_down", InputAction::makeKeyAction(SDLK_DOWN));

	inputConfig.emplace("mouse_left_button", InputAction::makeMouseAction(SDL_BUTTON_LEFT));
}

lune::InputSystem::~InputSystem()
{
	auto eventSubsystem = Engine::get()->findSubsystem<EventSubsystem>();
	for (auto& binding : mBindings)
		eventSubsystem->removeEventBinding(binding);
	mBindings.clear();
}

void lune::InputSystem::update(Scene* scene, double deltaTime)
{
	const auto& inputConfig = getInputActionMapConfig();

	auto view = scene->getRegistry().view<InputComponent>();

	for (auto [entity, input] : view.each())
	{
		for (auto& action : input.mActions)
		{
			auto findInputRes = inputConfig.find(action.mName);
			if (findInputRes != inputConfig.end())
			{
				const auto& inputConfigAction = findInputRes->second;

				switch (inputConfigAction.mType)
				{
				case InputAction::Type::Key:
				{
					const auto findKeyRes = mKeys.find(inputConfigAction.mKey);
					if (findKeyRes != mKeys.end())
					{
						action.mKeyEvent = findKeyRes->second.mEvent;
						action.mType = InputComponent::InputAction::Type::Key;
					}
					break;
				}
				case InputAction::Type::Mouse:
				{
					const auto findMouseRes = mMouseButtons.find(inputConfigAction.mKey);
					if (findMouseRes != mMouseButtons.end())
					{
						action.mMouseEvent.mMouseButton = findMouseRes->second.mEvent;
						action.mMouseEvent.mMouseMotion = mMouseMotionState.mEvent;
						action.mType = InputComponent::InputAction::Type::Mouse;
					}
					break;
				}
				}
			}
		}
	}
}

lune::InputSystem::KeyState lune::InputSystem::getKeyState(const SDL_Keycode key) const
{
	const auto& findRes = mKeys.find(key);
	return findRes != mKeys.end() ? findRes->second : KeyState();
}

lune::InputSystem::MouseButtonState lune::InputSystem::getMouseButtonState(uint8 button) const
{
	const auto findRes = mMouseButtons.find(button);
	return findRes != mMouseButtons.end() ? findRes->second : MouseButtonState();
}

lune::InputSystem::MouseMotionState lune::InputSystem::getMouseMotionState() const
{
	return mMouseMotionState;
}

void lune::InputSystem::warpMouse(float x, float y)
{
	auto window = SDL_GetWindowFromID(mWindowId);
	if (window)
	{
		SDL_WarpMouseInWindow(window, x, y);
	}
}

void lune::InputSystem::setShowCursor(const bool state) const
{
	if (state)
		SDL_ShowCursor();
	else
		SDL_HideCursor();
}

void lune::InputSystem::onKeyEvent(const SDL_Event& event)
{
	if (event.key.windowID != mWindowId)
		return;
	mKeys.insert_or_assign(event.key.key, KeyState(event.key));
}

void lune::InputSystem::onMouseButtonEvent(const SDL_Event& event)
{
	if (event.button.windowID != mWindowId)
		return;
	mMouseButtons.insert_or_assign(event.button.button, MouseButtonState(event.button));
}

void lune::InputSystem::onMouseMotionEvent(const SDL_Event& event)
{
	if (event.motion.windowID != mWindowId)
		return;
	mMouseMotionState = MouseMotionState(event.motion);
}

void lune::InputSystem::setWindowId(uint32 windowId)
{
	mWindowId = windowId;
}