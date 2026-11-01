#pragma once

#include <App\\Public\\CreateParams.h>

class IEngine {

public:
	virtual void Initialize(CreateParams& params) = 0;
	virtual void Update() = 0;
	virtual void Shutdown() = 0;

};