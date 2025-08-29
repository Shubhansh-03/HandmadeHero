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

global_variable bool Running;

struct Win32_offscreen_buffer
{
    bool BitmapDeviceContext;
    void *BitmapMemory;
    BITMAPINFO BitmapInfo;
    int BitmapWidth;
    int BitmapHeight;
    int BytesPerPixel = 4;
    int Pitch;
};



internal void 
RederWeirdGradient(Win32_offscreen_buffer *Buffer, int XOffset, int YOffset){

    int Width = Buffer->BitmapWidth;
    int Height = Buffer->BitmapHeight;
    uint8 *Row = (uint8 *)Buffer->BitmapMemory; 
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

internal void Win32ResizeDibSection(Win32_offscreen_buffer Buffer, int Width, int Height)
{
    
    OutputDebugStringA("HIT\n");

    if(Buffer.BitmapMemory){
        VirtualFree(Buffer.BitmapMemory, 0, MEM_RELEASE);
    }

    // if(!BitmapDeviceContext){
    //     BitmapDeviceContext = CreateCompatibleDC(0);
    // }

   Buffer.BitmapWidth = Width;
   Buffer.BitmapHeight = Height;

   Buffer.BitmapInfo = {};
   Buffer.BitmapInfo.bmiHeader.biSize = sizeof(Buffer.BitmapInfo.bmiHeader);
   Buffer.BitmapInfo.bmiHeader.biWidth = Buffer.BitmapWidth;
   Buffer.BitmapInfo.bmiHeader.biHeight = -Buffer.BitmapHeight;
   Buffer.BitmapInfo.bmiHeader.biPlanes = 1;
   Buffer.BitmapInfo.bmiHeader.biBitCount = 32;
   Buffer.BitmapInfo.bmiHeader.biCompression = BI_RGB;

    int BytesPerPixel = 4;
    int BitmapMemorySize = (Width*Height)*BytesPerPixel; 
    Buffer.BitmapMemory = VirtualAlloc(0, BitmapMemorySize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    Buffer.Pitch = Width*Buffer.BytesPerPixel;

    RederWeirdGradient(0, 0);
}

internal void Win32UpdateWindow(HDC DeviceContext, RECT ClientRect) 
{
    
    int WindowWidth = ClientRect.right - ClientRect.left;
    int WindowHeight = ClientRect.bottom - ClientRect.top;

    StretchDIBits(DeviceContext,
        /*
        X, Y, Width, Height, 
        X, Y, Width, Height,
        */
        0, 0, BitmapWidth, BitmapHeight,
        0, 0, WindowWidth, WindowHeight,
        BitmapMemory,
        &BitmapInfo,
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
        RECT ClientRect;
        GetClientRect(Window, &ClientRect);
        int width = (ClientRect.right - ClientRect.left);
        int height = (ClientRect.bottom - ClientRect.top);
        Win32ResizeDibSection(width, height);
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

        Win32UpdateWindow(DeviceContext, ClientRect);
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