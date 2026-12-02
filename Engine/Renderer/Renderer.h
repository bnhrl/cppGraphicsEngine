#pragma once

#include "Math/Vector2.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Uniforms.h"

namespace nu
{
	class Texture;

	class Renderer
	{
	public:
		bool Initialize(const char* name, int width, int height);
		void Shutdown();

		void Clear() const;
		void Present() const;
		
		bool BeginFrame();
		bool EndFrame();

		void BeginRenderPass();
		void BeginRenderPass(Texture& colorTexture, Texture& depthTexture);

		void EndRenderPass();

		void SetColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) const;
		void SetColor(float r, float g, float b, float a = 1.0f) const;
		
		void DrawPoint(float x, float y) const;
		void DrawLine(float x1, float y1, float x2, float y2) const;
		void DrawFillRect(float x, float y, float w, float h) const;
		void DrawRect(float x, float y, float w, float h) const;

		void DrawModel(const class Model& model, const struct Transform& transform) const;
		//void DrawTexture(const class Texture& texture, float x, float y, float angle = 0.0f, float scale = 1.0f, bool flipH = false, const Vector2& origin = Vector2{ 0.5f, 0.5f }) const;
		//void DrawTexture(const class Texture& texture, const struct Rect& source, float x, float y, float angle = 0.0f, float scale = 1.0f, bool flipH = false, const Vector2& origin = Vector2{ 0.5f, 0.5f }) const;

		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }

		void SetCamera(const Vector2& camera) { m_camera = camera; }
		void EnableCamera(bool enable = true) { m_cameraEnabled = enable; }

		SDL_GPUDevice* GetGPUDevice() const { return m_gpuDevice; }
		SDL_GPUCommandBuffer* GetGPUCommandBuffer() const { return m_commandBuffer; }
		SDL_GPUTexture* GetGPUSwapchainTexture() const { return m_swapchainTexture; }
		SDL_Window* GetWindow() const { return m_window; }

		void SetPipeline(const class Pipeline& pipeline) const;
		void SetVertexBuffer(const class VertexBuffer& vertexBuffer) const;
		void SetIndexBuffer(const class IndexBuffer& indexBuffer) const;
		void Draw(uint32_t vertexCount);
		void DrawIndex(const class IndexBuffer& indexBuffer) const;

		void SetVertexUniform(UniformSlot slot, const void* data, uint32_t size) const;
		void SetFragmentUniform(UniformSlot slot, const void* data, uint32_t size) const;

		void SetFragmentTexture(uint32_t slot, const class Texture& texture);
		void SetMaterial(const class MaterialInstance& materialInstance) const;

		void CreateDepthBuffer();

		void SetClearColor(const glm::vec3& clearColor) { m_clearColor = clearColor; }
		const glm::vec3& GetClearColor() const { return m_clearColor; }


		friend class TextRenderer;
		friend class Texture;
		friend class Shader;
		friend class VertexBuffer;
		friend class IndexBuffer;

	private:
		SDL_Window* m_window = nullptr;
		SDL_Renderer* m_renderer = nullptr;

		SDL_GPUDevice* m_gpuDevice = nullptr;
		SDL_GPUCommandBuffer* m_commandBuffer = nullptr;
		SDL_GPURenderPass* m_renderPass = nullptr;
		SDL_GPUTexture* m_depthTexture = nullptr;
		SDL_GPUTexture* m_swapchainTexture = nullptr;

		bool m_cameraEnabled = true;
		Vector2 m_camera{};

		int m_width = 0;
		int m_height = 0;

		glm::vec3 m_clearColor{ 0 };
	};
}
