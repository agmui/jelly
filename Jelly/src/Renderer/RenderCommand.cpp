//
// Created by agmui on 1/13/26.
//

#include "RenderCommand.h"

#ifdef JEL_PLATFORM_LINUX
#include "Platform/OpenGL/OpenGLRenderAPI.h"
#endif

namespace jel {
#ifdef JEL_PLATFORM_LINUX
    IRendererAPI *RenderCommand::s_RenderAPI = new OpenGLRenderAPI();
#endif

} // jel