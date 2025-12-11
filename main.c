#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <GL/gl3w.h>

SDL_Window *window = NULL;
SDL_GLContext glContext = NULL;

int SDLFail()
{
    SDL_LogError(SDL_LOG_CATEGORY_CUSTOM, "Error %s", SDL_GetError());
    return -1;
}

int CreateWindow()
{
    SDL_SetAppMetadata("Dolls in Pseudo Paradise", "0.1.0", "dev.hourai.dipp");

    if (!SDL_Init(SDL_INIT_VIDEO)) {return SDLFail();}
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 2);
    window = SDL_CreateWindow("Dolls in Pseudo Paradise", 640, 480, SDL_WINDOW_OPENGL);
    if (!window) {return SDLFail();}

    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {return SDLFail();}

    if (gl3wInit()) {
        printf("Failed to load OpenGL functions\n");
        return -1;
    }
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    SDL_GL_SetSwapInterval(1);

	const unsigned char *glVersion = glGetString(GL_VERSION);
	printf("GL version: %s\n", glVersion);

    return 0;
}

int GameLoop()
{
    int run = 1;
    SDL_Event event;
    SDL_zero(event);
    while (run)
    {
        /* PROCESS EVENTS */
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
                run = 0;
                break;
            
            default:
                break;
            }
        }
        /* UPDATE */
        // Clear Color Buffer
        glClear(GL_COLOR_BUFFER_BIT);
        
        /* RENDER*/
        SDL_GL_SwapWindow(window);
    }
    return 0;
}

int main()
{
    CreateWindow();
    GameLoop();
    return 0;
}