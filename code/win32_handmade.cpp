#include <windows.h>

#define internal static
#define local_persist static
#define global_variable static

local_persist bool Running;

internal void Win32ResizeDibSection(int width, int height)
{
}

LRESULT CALLBACK Win32MainWindowCallback(HWND Window,
                                         UINT Message,
                                         WPARAM WParam,
                                         LPARAM LParam)
{
    LRESULT Result = 0;
    switch (Message)
    {
    case WM_SIZE:
    {
        RECT ClientRect;
        GetClientRect(Window, &ClientRect);
        int width = (ClientRect.right - ClientRect.left);
        int height = (ClientRect.bottom - ClientRect.top);
        Win32ResizeDibSection(width, height);
    }
    break;
    case WM_DESTROY:
    {
        // PostQuitMessage(0);
        Running = false;
        OutputDebugStringA("Case B\n");
    }
    break;
    case WM_CLOSE:
    {
        Running = false;
        OutputDebugStringA("Case C\n");
    }
    break;
    case WM_ACTIVATEAPP:
    {
        OutputDebugStringA("Case D\n");
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT Paint;
        RECT ClientRect;
        GetClientRect(Window, &ClientRect);
        int width = (ClientRect.right - ClientRect.left);
        int height = (ClientRect.bottom - ClientRect.top);
        HDC DeviceContext = BeginPaint(Window, &Paint);
        static DWORD Operation = BLACKNESS;
        
        PatBlt(DeviceContext, Paint.rcPaint.left, Paint.rcPaint.top, (Paint.rcPaint.right - Paint.rcPaint.left), (Paint.rcPaint.bottom - Paint.rcPaint.top), Operation);
        if (Operation == BLACKNESS)
        {
            Operation = WHITENESS;
        }
        else
        {
            Operation = BLACKNESS;
        }
        EndPaint(Window, &Paint);
    }
    default:
    {
        // OutputDebugStringA("Case Z\n");
        Result = DefWindowProc(Window, Message, WParam, LParam);
    }
    break;
    }
    return Result;
}
int WINAPI WinMain(HINSTANCE Instance, HINSTANCE PrevInstance,
                   PSTR CommandLine, int ShowCode)
{
    WNDCLASS WindowClass = {};

    WindowClass.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    WindowClass.lpfnWndProc = Win32MainWindowCallback;
    WindowClass.hInstance = Instance;
    //   WindowClass.hIcon;
    WindowClass.lpszClassName = "HandmadeHeroWindowClass";

    if (RegisterClass(&WindowClass))
    {
        HWND WindowHandle =
            CreateWindowEx(
                0,
                WindowClass.lpszClassName,
                "Handmade Hero",
                WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                CW_USEDEFAULT,
                CW_USEDEFAULT,
                CW_USEDEFAULT,
                CW_USEDEFAULT,
                0,
                0,
                Instance,
                0);
        if (WindowHandle)
        {
            Running = true;
            while (Running)
            {
                MSG Message;
                BOOL MessageResult = GetMessage(&Message, 0, 0, 0);
                if (MessageResult > 0)
                {
                    TranslateMessage(&Message);
                    DispatchMessage(&Message);
                }
                else
                {
                    break;
                }
            }
        }
    }
    else
    {
        // TODO:
    }

    return (0);
}