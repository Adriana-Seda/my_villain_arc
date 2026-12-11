#include <Windows.h>
#include <stdint.h>

#define false 0;
#define true 1;

typedef struct tagOffScreenBuffer {
	BITMAPINFO dib_info;
	void *ptr_bitmap_mem;
	int client_window_height;
	int client_window_width;
} OffScreenBuffer;

typedef struct tagWindowDimension {
	int width;
	int height;
} WindowDimension;

LRESULT window_callback(HWND, UINT, WPARAM, LPARAM);
WindowDimension get_window_dimension(HWND);
static void resize_bitmap(OffScreenBuffer *, int, int);
static void update_bitmap(HDC, OffScreenBuffer *, int, int);
static void render_weird_gradient(OffScreenBuffer *, int, int);

static _Bool running;
static OffScreenBuffer offscreen_buffer;

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd){
				
		resize_bitmap(&offscreen_buffer, 1440, 1400);
		WNDCLASS window_class = {};
		window_class.style = CS_HREDRAW|CS_VREDRAW;
		window_class.lpfnWndProc = window_callback;
		window_class.hInstance = hInstance;
		window_class.lpszClassName = "my_villain_arc_window_class";
		
		if(!RegisterClass(&window_class)){
			OutputDebugStringA("Registration fail, returning");
			return 1;
		}
		
		HWND window_handle = CreateWindow(window_class.lpszClassName, "My Villain Arc", WS_OVERLAPPEDWINDOW|WS_VISIBLE,
										   CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
										   0, 0, hInstance, 0);										   
		
		if(!window_handle){
			OutputDebugStringA("Window creation fail, returning");
			return 1;
		}
		
		MSG message = {};
		running = true;
		int offset_row = 0;
		while(running){
			while(PeekMessage(&message, 0, 0, 0, PM_REMOVE)){
				if(message.message == WM_QUIT)
				{
					running = false;
				}
				TranslateMessage(&message);
				DispatchMessage(&message);
			}
			WindowDimension window_dimension = get_window_dimension(window_handle);
			HDC device_context = GetDC(window_handle);
			render_weird_gradient(&offscreen_buffer, offset_row, 0);
			update_bitmap(device_context, &offscreen_buffer, window_dimension.width, window_dimension.height);
			ReleaseDC(window_handle, device_context);
			offset_row++;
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
					running = false;
					OutputDebugStringA("WM_CLOSE\n");
				} break;
			case WM_DESTROY:{
					running = false;
					OutputDebugStringA("WM_DESTROY\n");
				} break;
			case WM_ACTIVATEAPP:{
					OutputDebugStringA("WM_ACTIVATEAPP\n");
				} break;
			case WM_PAINT:{
				PAINTSTRUCT paint;
				HDC device_context = BeginPaint(window_handle, &paint);
				EndPaint(window_handle, &paint);
				OutputDebugStringA("WM_PAINT\n");
				}break;
			default:{
				result = DefWindowProc(window_handle, u_message, w_param, l_param);
				} break;
			}
			return result;
}

WindowDimension get_window_dimension(HWND window_handle){
	
	WindowDimension window_dimension;
	RECT client_rect;
	GetClientRect(window_handle, &client_rect);
	window_dimension.width = client_rect.right - client_rect.left;
	window_dimension.height = client_rect.bottom - client_rect.top;
	return window_dimension;
}

static void resize_bitmap(OffScreenBuffer *buffer, int width, int height){
	
	buffer->client_window_width = width;
	buffer->client_window_height = height;
	
	if (buffer->ptr_bitmap_mem){
		VirtualFree(buffer->ptr_bitmap_mem, 0, MEM_RELEASE);
	}
	
	buffer->dib_info.bmiHeader.biSize = sizeof(buffer->dib_info.bmiHeader);
	buffer->dib_info.bmiHeader.biWidth = width;
	buffer->dib_info.bmiHeader.biHeight = -height;
	buffer->dib_info.bmiHeader.biPlanes = 1;
	buffer->dib_info.bmiHeader.biBitCount = 32;
	buffer->dib_info.bmiHeader.biCompression = BI_RGB;
	
	int bytes_per_pixel = 4;
	int bitmap_size = bytes_per_pixel * buffer->client_window_width * buffer->client_window_height;
	buffer->ptr_bitmap_mem = VirtualAlloc(0, bitmap_size, MEM_COMMIT, PAGE_READWRITE);
}

static void update_bitmap(HDC device_context, OffScreenBuffer *buffer, int width, int height){
	
	StretchDIBits(device_context, 0, 0, width, height,
					0, 0, buffer->client_window_width, buffer->client_window_height,
					buffer->ptr_bitmap_mem, &buffer->dib_info, DIB_RGB_COLORS, SRCCOPY);
}

static void render_weird_gradient(OffScreenBuffer *buffer, int offset_row, int offset_column){
	
	int width = buffer->client_window_width;
	int height = buffer->client_window_height;
	
	uint32_t *pixel = (uint32_t *)buffer->ptr_bitmap_mem;
	for (int column = 0; column < height; column++){
		for (int row = 0; row < width; row++){
			uint8_t blue = (uint8_t) (row + offset_row);
			uint8_t green = (uint8_t) column;
			
			*pixel = (green << 8) | blue;
			pixel++;
		}
	}
}