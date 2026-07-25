#include "lune/game_framework/systems/fpv_camera_movement_system.hxx"

#include "lune/game_framework/components/input.hxx"
#include "lune/game_framework/components/move.hxx"
#include "lune/game_framework/components/rotate.hxx"
#include "lune/game_framework/components/transform.hxx"
#include "lune/game_framework/scene.hxx"
#include "lune/game_framework/systems/input_system.hxx"

#include <SDL3/SDL.h>

void lune::FirstPersonCameraMovementSystem::update(Scene* scene, double deltaTime)
{
	auto view = scene->getRegistry().view<MoveComponent, RotateComponent, InputComponent, TransformComponent>();

	for (auto [entity, moveComp, rotComp, inputComp, transformComp] : view.each())
	{
		const double speed = moveComp.speed * deltaTime;
		for (auto& action : inputComp.mActions)
		{
			if (action.mName == "mouse_left_button" && action.mMouseEvent.mMouseButton.down)
			{
				const auto& mouseState = action.mMouseEvent.mMouseMotion;

				SDL_Window* window = SDL_GetWindowFromID(action.mMouseEvent.mMouseButton.windowID);

				int w, h;
				SDL_GetWindowSize(window, &w, &h);

				const float halfW = static_cast<float>(w) * 0.5f;
				const float halfH = static_cast<float>(h) * 0.5f;

				if (mouseState.x && mouseState.x != halfW)
				{
					const auto coefDist = lnm::clamp(halfW / mouseState.x - 1, -0.1f, 0.1f);
					transformComp.rotate(-lnm::radians(rotComp.speed * coefDist), upAxis);
				}
				if (mouseState.y && mouseState.y != halfH)
				{
					const auto coefDist = lnm::clamp(halfH / mouseState.y - 1, -0.1f, 0.1f);
					transformComp.rotate(-lnm::radians(rotComp.speed * coefDist), transformComp.mOrientation * rightAxis);
				}

				SDL_HideCursor();
				SDL_WarpMouseInWindow(window, halfW, halfH);
			}
			else if (action.mName == "mouse_left_button" && !action.mMouseEvent.mMouseButton.down)
			{
				SDL_ShowCursor();
			}

			if (!action.mKeyEvent.down)
				continue;

			if (action.mName == "move_front")
				transformComp.move(forwardAxis * lnm::vec3(speed));
			else if (action.mName == "move_back")
				transformComp.move(-(forwardAxis * lnm::vec3(speed)));
			if (action.mName == "move_left")
				transformComp.move(-(rightAxis * lnm::vec3(speed)));
			else if (action.mName == "move_right")
				transformComp.move(rightAxis * lnm::vec3(speed));
			if (action.mName == "move_up")
				transformComp.translate(upAxis * lnm::vec3(speed));
			else if (action.mName == "move_down")
				transformComp.translate(-(upAxis * lnm::vec3(speed)));

			if (action.mName == "yaw_left")
				transformComp.rotate(-lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * upAxis);
			else if (action.mName == "yaw_right")
				transformComp.rotate(lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * upAxis);
			if (action.mName == "pitch_up")
				transformComp.rotate(-lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * rightAxis);
			else if (action.mName == "pitch_down")
				transformComp.rotate(lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * rightAxis);
			if (action.mName == "roll_left")
				transformComp.rotate(lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * forwardAxis);
			else if (action.mName == "roll_right")
				transformComp.rotate(-lnm::radians(rotComp.speed * deltaTime), transformComp.mOrientation * forwardAxis);
		}
	}
}