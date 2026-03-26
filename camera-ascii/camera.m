#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>
#include <stdlib.h>

// from main.c
extern void process_frame(unsigned char *data, int width, int height);

@interface CamDelegate : NSObject <AVCaptureVideoDataOutputSampleBufferDelegate>
@end

@implementation CamDelegate

- (void)captureOutput:(AVCaptureOutput *)output
didOutputSampleBuffer:(CMSampleBufferRef)sampleBuffer
fromConnection:(AVCaptureConnection *)connection {

    CVImageBufferRef buffer = CMSampleBufferGetImageBuffer(sampleBuffer);
    CVPixelBufferLockBaseAddress(buffer, 0);

    int width  = (int)CVPixelBufferGetWidth(buffer);
    int height = (int)CVPixelBufferGetHeight(buffer);

    unsigned char *bgra = (unsigned char *)CVPixelBufferGetBaseAddress(buffer);

    // allocate RGB buffer
    unsigned char *rgb = malloc(width * height * 3);

    for (int i = 0, j = 0; i < width * height * 4; i += 4, j += 3) {
        rgb[j + 0] = bgra[i + 2]; // R
        rgb[j + 1] = bgra[i + 1]; // G
        rgb[j + 2] = bgra[i + 0]; // B
    }

    process_frame(rgb, width, height);

    free(rgb);
    CVPixelBufferUnlockBaseAddress(buffer, 0);
}

@end

void start_camera() {
    AVCaptureSession *session = [[AVCaptureSession alloc] init];

    AVCaptureDevice *device =
        [AVCaptureDevice defaultDeviceWithMediaType:AVMediaTypeVideo];

    AVCaptureDeviceInput *input =
        [AVCaptureDeviceInput deviceInputWithDevice:device error:nil];

    [session addInput:input];

    AVCaptureVideoDataOutput *output = [[AVCaptureVideoDataOutput alloc] init];

    // force BGRA
    [output setVideoSettings:@{
        (id)kCVPixelBufferPixelFormatTypeKey:
        @(kCVPixelFormatType_32BGRA)
    }];

    dispatch_queue_t queue = dispatch_queue_create("cam_queue", NULL);

    CamDelegate *delegate = [[CamDelegate alloc] init];
    [output setSampleBufferDelegate:delegate queue:queue];

    [session addOutput:output];
    [session startRunning];

    [[NSRunLoop currentRunLoop] run];
}