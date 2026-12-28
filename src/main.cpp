#include "pch.h"
#include "MainWindow.h"

// D3D12 相关 dll 不能放在 dll 搜索目录，否则如果 OS 的 D3D12 运行时更新将会错误加
// 载随程序部署的旧版本依赖 dll。
// 
// 如何随程序部署 WARP：
// 1. 引入 Microsoft.Direct3D.WARP 包
// 2. 出于和 D3D12Core.dll 相同的原因，d3d10warp.dll 也不能放在 dll 搜索目录
// 3. 和 D3D12Core.dll 不同，我们必须手动加载 d3d10warp.dll。步骤如下：
//   1) 确保 d3d10warp.dll 尚未加载
//   2) 如果 D3D12Core.dll 尚未加载，先进行一次 ppDevice 为空的 D3D12CreateDevice
//      来加载它
//   3) 检查加载的 D3D12Core.dll 的位置，如果加载了随程序部署的版本就手动加载随程序
//      部署的 d3d10warp.dll
// 
// 随程序部署 WARP 的前提是我们可以控制 d3d10warp.dll 的加载时机，如果这无法做到，使
// 用系统的 WARP 也没问题。但 Debug 配置下最好使用最新的 WARP，旧版本 WARP 存在 bug，
// Debug 配置下会崩溃。
extern "C" {
	__declspec(dllexport) extern const UINT D3D12SDKVersion = D3D12_SDK_VERSION;
	__declspec(dllexport) extern const char* D3D12SDKPath = ".\\D3D12\\";
}

int APIENTRY wWinMain(
	_In_ HINSTANCE /*hInstance*/,
	_In_opt_ HINSTANCE /*hPrevInstance*/,
	_In_ LPWSTR /*lpCmdLine*/,
	_In_ int /*nCmdShow*/
) {
	winrt::init_apartment(winrt::apartment_type::single_threaded);

	MainWindow mainWindow;
	if (!mainWindow.Create()) {
		return 1;
	}

	return mainWindow.MessageLoop();
}
