#pragma once

class ImGuiLayer
{
public:
	ImGuiLayer();
	~ImGuiLayer();

	void Init();
	void Terminate();

	virtual void OnUpdate( float time );
	virtual void OnImGuiRender();

	void BeginRender();
	void EndRender();

private:

};

