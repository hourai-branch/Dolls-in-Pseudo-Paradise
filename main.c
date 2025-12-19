#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <GL/gl3w.h>
#include <gleed.h>

SDL_Window *window = NULL;
SDL_GLContext glContext = NULL;
SDL_Renderer *renderer = NULL;
SDL_Surface *GUIbackgroundImageSurface = NULL;
SDL_Texture *GUIbackgroundTexture = NULL;
SDL_Texture *StageVideoTexture = NULL;

GleedMovie *movie = NULL;

int SCREEN_WIDTH = (1920 / 4 * 3); // 960
int SCREEN_HEIGHT = 1080; //720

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
    window = SDL_CreateWindow("Dolls in Pseudo Paradise", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_OPENGL);
    if (!window) {return SDLFail();}

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {return SDLFail();}

    //glContext = SDL_GL_CreateContext(window);
    //if (!glContext) {return SDLFail();}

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

int GUIinit()
{
    GUIbackgroundImageSurface = SDL_LoadBMP("assets/ui/leather.bmp");
    if (!GUIbackgroundImageSurface) {printf("Background Image not loaded\n");}
    GUIbackgroundTexture = SDL_CreateTextureFromSurface(renderer, GUIbackgroundImageSurface);
    if (!GUIbackgroundTexture) {printf("Background Surface not Created\n");}
    return 0;
}

int GleedInit()
{
    movie = GleedOpen("assets/levels/kagome/kagome720.webm");
    if (!movie) {fprintf(stderr, "Gleed failed to open movie: %s/n", GleedGetError()); return -1;}
    GleedSelectTrack(movie, GLEED_TRACK_TYPE_VIDEO, 0);
    StageVideoTexture = GleedCreatePlaybackTexture(movie, renderer);
    printf("Initialized GLEED\n");
    return 0;
}

int GameLoop()
{
    SDL_FRect StageVideoTextureDrawRect = {
        .x = (300),
        .y = (0),
        .w = (690),
        .h = (720),
    };
    SDL_FRect GameViewport = {
        .x = (50),
        .y = (50),
        .w = (SCREEN_WIDTH * 0.5),
        .h = (SCREEN_HEIGHT * 0.9)
    };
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
        //glClear(GL_COLOR_BUFFER_BIT);
        GleedDecodeVideoFrame(movie);
        GleedUpdatePlaybackTexture(movie, StageVideoTexture);
        
        /* CLIP STAGE VIDEO */
        /* RENDER STAGE VIDEO */
        SDL_RenderTexture(renderer, GUIbackgroundTexture, NULL, NULL);
        SDL_RenderTexture(renderer, StageVideoTexture, &StageVideoTextureDrawRect, &GameViewport);

        /* PRESENT FRAME */
        SDL_RenderPresent(renderer);

        /* POST-RENDER */
        GleedNextVideoFrame(movie);
    }
    return 0;
}

int main()
{
    CreateWindow();
    if (GleedInit() == -1) {return -1;}
    GUIinit();
    GameLoop();
    return 0;
}