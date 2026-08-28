#include <Windows.h>

LRESULT window_callback(HWND, UINT, WPARAM, LPARAM);
						
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd){
				
		WNDCLASS window_class = {};
		window_class.lpfnWndProc = window_callback;
		window_class.hInstance = hInstance;
		window_class.lpszClassName = "my_villain_arc_window_class";
		
		ATOM reg_class_atom = RegisterClass(&window_class);
		
		if(!reg_class_atom){
			OutputDebugStringA("Registration fail, returning");
			return 1;
		}
		
		HWND window_handle = CreateWindow(MAKEINTATOM(reg_class_atom), "My Villain Arc", WS_OVERLAPPEDWINDOW|WS_VISIBLE,
										   CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
										   0, 0, hInstance, 0);
										   
		
		if(!window_handle){
			OutputDebugStringA("Window creation fail, returning");
			return 1;
		}
		
		MSG message = {};
		for (;;){
			BOOL message_result = GetMessage(&message, 0, 0, 0);
			if (message_result > 0){
				TranslateMessage(&message);
				DispatchMessage(&message);
			}
			else{
				break;
			}
		}
		return 0;
}

LRESULT window_callback(HWND window_handle, UINT u_message, WPARAM w_param, LPARAM l_param){
			
			LRESULT result = 0;
			
			switch(u_message){
			case WM_SIZE:{
					OutputDebugStringA("WM_SIZE\n");
				} break;
			case WM_CLOSE:{
					OutputDebugStringA("WM_CLOSE\n");
				} break;
			case WM_DESTROY:{
					OutputDebugStringA("WM_DESTROY\n");
				} break;
			case WM_ACTIVATEAPP:{
					OutputDebugStringA("WM_ACTIVATEAPP\n");
				} break;
			default:{
				result = DefWindowProc(window_handle, u_message, w_param, l_param);
				} break;
			}
}