#include <windows.h>
#include <stdint.h>

#define internal static
#define local_persist static
#define global_variable static

typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;


struct Win32_offscreen_buffer
{
    bool DeviceContext;
    void *Memory;
    BITMAPINFO Info;
    int Width;
    int Height;
    int BytesPerPixel = 4;
    int Pitch;
};

struct win32_window_dimension
{
    int Width;
    int Height;
};

win32_window_dimension
GetWindowDimension(HWND Window){
    win32_window_dimension Result;

    RECT ClientRect;
    GetClientRect(Window, &ClientRect);
    Result.Width = ClientRect.right - ClientRect.left;
    Result.Height = ClientRect.bottom - ClientRect.top;

    return Result;
}

global_variable bool Running;
global_variable Win32_offscreen_buffer GlobalBackbuffer;

internal void 
RenderWeirdGradient(Win32_offscreen_buffer *Buffer, int XOffset, int YOffset){

    int Width = Buffer->Width;
    int Height = Buffer->Height;
    uint8 *Row = (uint8 *)Buffer->Memory; 
    for(int Y=0; Y<Height;Y++){
        uint8 *Pixel = (uint8 *)Row;
        for(int X=0; X<Width; X++){
            /*
                Pixel in memory: 00 00 00 00
                                 BB GG RR xx
            */
            *Pixel = (uint8)X;
            ++Pixel;

            *Pixel = (uint8)Y;
            ++Pixel;

            *Pixel = 0;
            ++Pixel;

            *Pixel = 0;
            ++Pixel;

        }
        Row += Buffer->Pitch;
    }

}

internal void Win32ResizeDibSection(Win32_offscreen_buffer *Buffer, int Width, int Height)
{
    
    OutputDebugStringA("HIT\n");

    if(Buffer->Memory){
        VirtualFree(Buffer->Memory, 0, MEM_RELEASE);
    }

    // if(!BitmapDeviceContext){
    //     BitmapDeviceContext = CreateCompatibleDC(0);
    // }

   Buffer->Width = Width;
   Buffer->Height = Height;
   Buffer->BytesPerPixel = 4;

   Buffer->Info = {};
   Buffer->Info.bmiHeader.biSize = sizeof(Buffer->Info.bmiHeader);
   Buffer->Info.bmiHeader.biWidth = Buffer->Width;
   Buffer->Info.bmiHeader.biHeight = -Buffer->Height;
   Buffer->Info.bmiHeader.biPlanes = 1;
   Buffer->Info.bmiHeader.biBitCount = 32;
   Buffer->Info.bmiHeader.biCompression = BI_RGB;

    int BytesPerPixel = 4;
    int BitmapMemorySize = (Width*Height)*Buffer->BytesPerPixel; 
    Buffer->Memory = VirtualAlloc(0, BitmapMemorySize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    Buffer->Pitch = Width*Buffer->BytesPerPixel;

    RenderWeirdGradient(Buffer, 0, 0);
}

internal void Win32DisplayBufferInWindow(HDC DeviceContext, RECT ClientRect, Win32_offscreen_buffer Buffer) 
{
    
    int WindowWidth = ClientRect.right - ClientRect.left;
    int WindowHeight = ClientRect.bottom - ClientRect.top;

    StretchDIBits(DeviceContext,
        /*
        X, Y, Width, Height, 
        X, Y, Width, Height,
        */
        0, 0, Buffer.Width, Buffer.Height,
        0, 0, WindowWidth, WindowHeight,
        Buffer.Memory,
        &Buffer.Info,
        DIB_RGB_COLORS, SRCCOPY
    );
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
        win32_window_dimension Dimension = GetWindowDimension(Window);
        Win32ResizeDibSection(&GlobalBackbuffer, Dimension.Width, Dimension.Height);
        OutputDebugStringA("WM_SIZE\n");
    }
    break;
    case WM_DESTROY:
    {
        // PostQuitMessage(0);
        Running = false;
        OutputDebugStringA("WM_DESTROY\n");
    }
    break;
    case WM_CLOSE:
    {
        Running = false;
        OutputDebugStringA("WM_CLOSE\n");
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
        // int Width = Paint.rcPaint.right - Paint.rcPaint.left;
        // int Height = Paint.rcPaint.bottom - Paint.rcPaint.top;
        HDC DeviceContext = BeginPaint(Window, &Paint);
        // int X = Paint.rcPaint.left;
        // int Y = Paint.rcPaint.right;

        Win32DisplayBufferInWindow(DeviceContext, ClientRect, GlobalBackbuffer);
        EndPaint(Window, &Paint);
    }
    break;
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

    WindowClass.style = CS_HREDRAW | CS_VREDRAW;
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
                if (PeekMessage(&Message, 0, 0, 0, PM_REMOVE))
                {
                    if(Message.message == WM_QUIT){
                        Running = false;
                    }
                    TranslateMessage(&Message);
                    DispatchMessage(&Message);
                }
                RenderWeirdGradient(&GlobalBackbuffer, 0, 0);
            }
        }
    }
    else
    {
        // TODO:
    }

    return (0);
}