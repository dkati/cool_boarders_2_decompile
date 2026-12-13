/* Reading and writing pictures with Windows' own decoders (WIC) */
#define COBJMACROS
#include <windows.h>
#include <wincodec.h>
#include <stdlib.h>
#include "editor.h"

static IWICImagingFactory *factory(void)
{
    static IWICImagingFactory *f;
    if (!f) {
        CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
        if (FAILED(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&f)))
            f = NULL;
    }
    return f;
}

#define RELEASE(type, p) do { if (p) type##_Release(p); } while (0)

int image_load(Image *m, const wchar_t *path, int max)
{
    IWICImagingFactory *f = factory();
    IWICBitmapDecoder *file = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *colours = NULL;
    IWICBitmapScaler *smaller = NULL;
    UINT w = 0, h = 0;
    Image out = {0};
    int good = 0;
    if (f && SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(f, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &file)) &&
        SUCCEEDED(IWICBitmapDecoder_GetFrame(file, 0, &frame)) &&
        SUCCEEDED(IWICImagingFactory_CreateFormatConverter(f, &colours)) &&
        SUCCEEDED(IWICFormatConverter_Initialize(colours, (IWICBitmapSource *)frame, &GUID_WICPixelFormat32bppBGRA,
                                                 WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(IWICFormatConverter_GetSize(colours, &w, &h)) && w && h) {
        IWICBitmapSource *from = (IWICBitmapSource *)colours;
        UINT most = w > h ? w : h;
        good = 1;
        if (most > (UINT)max) {
            w = (UINT)MulDiv((int)w, max, (int)most);
            h = (UINT)MulDiv((int)h, max, (int)most);
            w += !w;
            h += !h;
            good = SUCCEEDED(IWICImagingFactory_CreateBitmapScaler(f, &smaller)) &&
                   SUCCEEDED(IWICBitmapScaler_Initialize(smaller, from, w, h, WICBitmapInterpolationModeFant));
            from = (IWICBitmapSource *)smaller;
        }
        out = (Image){good ? malloc((size_t)w * h * 4) : NULL, (int)w, (int)h};
        good = out.bgra && SUCCEEDED(IWICBitmapSource_CopyPixels(from, NULL, w * 4, w * h * 4, out.bgra));
    }
    RELEASE(IWICBitmapScaler, smaller);
    RELEASE(IWICFormatConverter, colours);
    RELEASE(IWICBitmapFrameDecode, frame);
    RELEASE(IWICBitmapDecoder, file);
    if (good) {
        image_free(m);
        *m = out;
    } else {
        image_free(&out);
    }
    return good;
}

int picture_export(const Picture *p, const wchar_t *path)
{
    enum { TIMES = 8, W = BOARD_W * TIMES, H = BOARD_H * TIMES };
    IWICImagingFactory *f = factory();
    IWICStream *file = NULL;
    IWICBitmapEncoder *png = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    uint8_t *q = malloc(W * H * 4);
    int good = 0;
    if (!q)
        return 0;
    for (int i = 0; i < W * H; i++) {
        int at = i / W / TIMES * BOARD_W + i % W / TIMES, c = p->p[at];
        q[i * 4] = (uint8_t)blue(c);
        q[i * 4 + 1] = (uint8_t)green(c);
        q[i * 4 + 2] = (uint8_t)red(c);
        q[i * 4 + 3] = outlines[p->style][at] ? 255 : 0;
    }
    if (f && SUCCEEDED(IWICImagingFactory_CreateStream(f, &file)) &&
        SUCCEEDED(IWICStream_InitializeFromFilename(file, path, GENERIC_WRITE)) &&
        SUCCEEDED(IWICImagingFactory_CreateEncoder(f, &GUID_ContainerFormatPng, NULL, &png)) &&
        SUCCEEDED(IWICBitmapEncoder_Initialize(png, (IStream *)file, WICBitmapEncoderNoCache)) &&
        SUCCEEDED(IWICBitmapEncoder_CreateNewFrame(png, &frame, NULL)) &&
        SUCCEEDED(IWICBitmapFrameEncode_Initialize(frame, NULL)) &&
        SUCCEEDED(IWICBitmapFrameEncode_SetSize(frame, W, H)) &&
        SUCCEEDED(IWICBitmapFrameEncode_SetPixelFormat(frame, &format)) &&
        IsEqualGUID(&format, &GUID_WICPixelFormat32bppBGRA) &&
        SUCCEEDED(IWICBitmapFrameEncode_WritePixels(frame, H, W * 4, W * H * 4, q)) &&
        SUCCEEDED(IWICBitmapFrameEncode_Commit(frame)) && SUCCEEDED(IWICBitmapEncoder_Commit(png)))
        good = 1;
    RELEASE(IWICBitmapFrameEncode, frame);
    RELEASE(IWICBitmapEncoder, png);
    RELEASE(IWICStream, file);
    free(q);
    return good;
}
