#include "sppch.h"
#include "D3D11Context.h"

#include "RendererCommon.h"

#include "ApplicationCore/Application.h"

DirectXContext::DirectXContext()
{
}

DirectXContext::~DirectXContext()
{
}

void DirectXContext::Create()
{
	DXGI_SWAP_CHAIN_DESC swapChainDesc{};
	swapChainDesc.BufferDesc.Width = 0;
	swapChainDesc.BufferDesc.Height = 0;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	swapChainDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	swapChainDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.OutputWindow = ( HWND ) Application::Get().GetWindow().GetNativeWindow();
	swapChainDesc.Windowed = TRUE;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	swapChainDesc.Flags = 0u;

	::D3D11CreateDeviceAndSwapChain( nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &swapChainDesc, &m_pSwapchain, &m_pDevice, nullptr, &m_pDeviceContext );

	ID3D11Texture2D* pBackBuffer = nullptr;
	m_pSwapchain->GetBuffer( 0, IID_PPV_ARGS( &pBackBuffer ) );

	m_pDevice->CreateRenderTargetView( pBackBuffer, nullptr, &m_pRenderTargetView );

	pBackBuffer->Release();
}

void DirectXContext::Begin()
{
	const float clearColor[ 4 ] = { 0.45f, 0.55f, 0.60f, 1.0f };

	m_pDeviceContext->OMSetRenderTargets( 1, &m_pRenderTargetView, nullptr );
	m_pDeviceContext->ClearRenderTargetView( m_pRenderTargetView, clearColor );
}

void DirectXContext::End()
{
	m_pSwapchain->Present( 1u, 0u );
}

void DirectXContext::Terminate()
{
	DX_FREE_RESOURCE( m_pRenderTargetView );
	DX_FREE_RESOURCE( m_pDeviceContext );
	DX_FREE_RESOURCE( m_pSwapchain );
	DX_FREE_RESOURCE( m_pDevice );
}

void DirectXContext::Resize( uint32_t w, uint32_t h )
{
	m_pDeviceContext->OMSetRenderTargets( 0, 0, 0 );
	m_pRenderTargetView->Release();

	m_pSwapchain->ResizeBuffers( 2, 0, 0, DXGI_FORMAT_B8G8R8A8_UNORM, 0 );
	
	ID3D11Texture2D* pBackBuffer = nullptr;
	m_pSwapchain->GetBuffer( 0, IID_PPV_ARGS( &pBackBuffer ) );

	m_pDevice->CreateRenderTargetView( pBackBuffer, nullptr, &m_pRenderTargetView );

	pBackBuffer->Release();

	D3D11_VIEWPORT viewport{};
	viewport.Width = ( float ) w;
	viewport.Height = ( float ) h;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;

	m_pDeviceContext->RSSetViewports( 1, &viewport );
}
