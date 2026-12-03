#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"
#include "Resources/ResourceManager.h"
#include "Renderer/Texture.h"

using namespace nu;

//#define RTT
#define POST_PROCESS

int main()
{
    SetWorkingDirectory("Assets");

    // INITIALIZATION
    Engine::Instance().Initialize();

    // ENGINE PARTS
    auto& engineTime = Engine::Instance().GetTime();
    auto& renderer = Engine::Instance().GetRenderer();
    auto& editor = Engine::Instance().GetEditor();

    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );
    Resources().AddResource("render_texture", colorTexture);

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );
    Resources().AddResource("depth_texture", depthTexture);

    Scene scene;
    scene.Load("scenes/scene.json");

    // MAIN LOOP
    bool quit = false;
    while (!quit) 
    {
        // UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            editor.ProcessEvent(event);

            if (event.type == SDL_EVENT_QUIT) 
                quit = true;
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        // ENGINE
        Engine::Instance().Update();
        float dt = engineTime.GetDeltaTime();
        float time = engineTime.GetTime();

        // SCENE
        scene.Update(dt);

        // EDITOR
        editor.BeginFrame();
        editor.Update(scene);

        // RENDER
        if (renderer.BeginFrame())
        {
#ifdef RTT
            // render to texture
            scene.GetActorByName("Spot")->SetActive(false);
            scene.GetActorByName("TextureCamera")->SetActive(true);
            scene.GetActorByName("Camera")->SetActive(false);
            
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            // render to screen
            scene.GetActorByName("Spot")->SetActive(true);
            scene.GetActorByName("TextureCamera")->SetActive(false);
            scene.GetActorByName("Camera")->SetActive(true);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            renderer.EndRenderPass();

            editor.Draw(renderer);
            renderer.EndFrame();
#elif defined(POST_PROCESS)
            // render to texture
            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            renderer.EndRenderPass();

            // render to screen
            renderer.BeginRenderPass();
            scene.GetActorByName("PostProcess")->Draw(renderer);
            renderer.EndRenderPass();

            editor.Draw(renderer);
            renderer.EndFrame();
#else
            renderer.BeginRenderPass();

            scene.Draw(renderer);

            renderer.EndRenderPass();
            editor.Draw(renderer);
            renderer.EndFrame();
#endif
        }
    }

    // SHUTDOWN
    Engine::Instance().Shutdown();

    return 0;
}

