#pragma once

#include <d3d11.h>

class DirectXContext
{
public:
	DirectXContext();
	~DirectXContext();

	ID3D11Device* GetDevice() const { return m_pDevice; }
	ID3D11DeviceContext* GetDeviceContext() const { return m_pDeviceContext; }

public:
	void Create();
	void Begin();
	void End();
	void Terminate();

private:
	ID3D11Device* m_pDevice = nullptr;
	IDXGISwapChain* m_pSwapchain = nullptr;
	ID3D11DeviceContext* m_pDeviceContext = nullptr;
	ID3D11RenderTargetView* m_pRenderTargetView = nullptr;
};
