#pragma once

#include <App\\Public\\CreateParams.h>

class IEngine {

public:
	virtual void Initialize(EngineCreateParams& params) = 0;
	virtual void Update() = 0;
	virtual void Shutdown() = 0;

};