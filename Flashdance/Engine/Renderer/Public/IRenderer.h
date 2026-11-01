#pragma once

#include <PlatformWin32\\Public\\IWindow.h>


struct RenderData;


// This exposes the Renderer Module's API to the Public; only these functions are visible
// The rest is Private implementation.
class IRenderer {
public:

virtual void Initialize(IWindow* window) = 0;
virtual void Shutdown() = 0;


virtual void BeginFrame() = 0;
virtual void Render(const RenderData& data) = 0;
virtual void EndFrame () = 0;



};