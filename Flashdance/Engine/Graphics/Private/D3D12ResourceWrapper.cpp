#include "D3D12ResourceWrapper.h"

void D3D12ResourceWrapper::Create()
{

}

void D3D12ResourceWrapper::Destroy()
{
	this->shouldDestroy = true;
}
