#pragma once

#include <dxgi1_6.h>
#include <Core\\Public\\Logger.h>

struct HRDUMMY {};

static const HRDUMMY checkHR;

HRESULT operator >> (HRESULT& hr, HRDUMMY dummy) {
	if ( SUCCEEDED(hr) ) return hr;

	Logger& log = Logger::GetInstance();
	log.LogError(L"Hresult failed", SYSTEM_RENDERER);

	return hr;
}