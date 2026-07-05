#pragma once

#include "lune/vulkan/depth_image.hxx"
#include "lune/vulkan/msaa_image.hxx"

#include "vulkan_core.hxx"

#include <memory>
#include <vector>
#include <vulkan/vulkan_handles.hpp>

struct SDL_Window;
struct ImGui_ImplVulkanH_Window;
struct ImGuiContext;

namespace lune::vulkan
{
	using UniqueView = std::unique_ptr<class View>;

	class View final
	{
	public:
		View() = default;
		View(SDL_Window* window, vk::SurfaceKHR surface);

		View(View&) = delete;
		View(View&&) = default;
		~View();

		static UniqueView create(SDL_Window* window);

		bool beginNextFrame();
		void beginRenderPass();
		void sumbit();

		vk::Extent2D getCurrentExtent() const { return mCurrentExtent; };
		vk::SurfaceKHR getSurface() const { return mSurface; }
		uint32 getImageCount() const { return mSwapchainImageViews.size(); }
		uint32 getImageIndex() const { return mImageIndex; }
		SDL_Window* getWindow() const { return mWindow; }
		ImGui_ImplVulkanH_Window* getImGuiWindow() { return mImGuiWindow; }

		uint32 getCurrentFrame() const { return mCurrentFrame; }

		vk::CommandPool getCurrentFrameCopyCmdPool() const { return mTransferCommandPools[mCurrentFrame]; }

		vk::CommandBuffer getCurrentFrameCmdBuffer() const { return mImageCommandBuffers[mCurrentFrame]; }
		vk::CommandBuffer getCurrentFrameCopyCmdBuffer() const { return mCopyCommandBuffers[mCurrentFrame]; }

		void updateViewSize();

	private:
		void init();

		void recreateSwapchain();

		bool updateExtent();

		void createSwapchain();

		void cleanupSwapchain(vk::SwapchainKHR swapchain);

		void createImageViews();

		void createCommandPools();

		void createCommandBuffers();

		void createFramebuffers();

		void createFences();

		void createSemaphores();

		void createImGui();
		void shutdownImGui();

		SDL_Window* mWindow{nullptr};

		ImGuiContext* mImGuiContext{};

		ImGui_ImplVulkanH_Window* mImGuiWindow{};

		uint32 mImageIndex{};
		uint32 mCurrentFrame{};

		std::array<vk::CommandPool, vulkan::maxFramesInFlight> mGraphicsCommandPools{};
		std::array<vk::CommandPool, vulkan::maxFramesInFlight> mTransferCommandPools{};

		std::array<vk::CommandBuffer, maxFramesInFlight> mImageCommandBuffers{};
		std::array<vk::CommandBuffer, maxFramesInFlight> mCopyCommandBuffers{};

		UniqueDepthImage mDepthImage;

		UniqueMsaaImage mMsaaImage;

		vk::SurfaceKHR mSurface;

		vk::SwapchainKHR mSwapchain;

		vk::Extent2D mCurrentExtent;

		std::vector<vk::ImageView> mSwapchainImageViews;
		uint32 mMinImageCount{};

		std::vector<vk::Framebuffer> mFramebuffers;

		std::array<vk::Fence, maxFramesInFlight> mInFlightFences;

		std::array<vk::Semaphore, maxFramesInFlight> mImageAvailableSemaphores;

		std::array<vk::Semaphore, maxFramesInFlight> mCopyCompleteSemaphores;

		std::array<vk::Semaphore, maxFramesInFlight> mRenderFinishedSemaphores;
	};
} // namespace lune::vulkan
