#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface LocalWhisperBridgeSegment : NSObject

@property (nonatomic, readonly) NSTimeInterval startSeconds;
@property (nonatomic, readonly) NSTimeInterval endSeconds;
@property (nonatomic, copy, readonly) NSString *text;

- (instancetype)initWithStartSeconds:(NSTimeInterval)startSeconds
                          endSeconds:(NSTimeInterval)endSeconds
                                text:(NSString *)text NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

@end

typedef void (^LocalWhisperBridgeProgressHandler)(double progress);

@interface LocalWhisperBridge : NSObject

+ (nullable NSArray<LocalWhisperBridgeSegment *> *)transcribeSamples:(NSData *)samples
                                                           modelPath:(NSString *)modelPath
                                                        languageCode:(NSString *)languageCode
                                                    useCoreMLEncoder:(BOOL)useCoreMLEncoder
                                                     progressHandler:(nullable LocalWhisperBridgeProgressHandler)progressHandler
                                                               error:(NSError **)error
    NS_SWIFT_NAME(transcribeSamples(_:modelPath:languageCode:useCoreMLEncoder:progressHandler:));

/// Same as above, with two extra controls:
/// - `useGPU`: iOS does not allow GPU work from a backgrounded app, so callers pass
///   `NO` while the app is in the background (for example recording with the screen locked).
/// - `keepModelLoaded`: keep the loaded model between calls with the same model and
///   options, for callers that transcribe many short chunks (live transcription).
///   Call `releaseCachedModel` when done.
+ (nullable NSArray<LocalWhisperBridgeSegment *> *)transcribeSamples:(NSData *)samples
                                                           modelPath:(NSString *)modelPath
                                                        languageCode:(NSString *)languageCode
                                                    useCoreMLEncoder:(BOOL)useCoreMLEncoder
                                                              useGPU:(BOOL)useGPU
                                                     keepModelLoaded:(BOOL)keepModelLoaded
                                                     progressHandler:(nullable LocalWhisperBridgeProgressHandler)progressHandler
                                                               error:(NSError **)error
    NS_SWIFT_NAME(transcribeSamples(_:modelPath:languageCode:useCoreMLEncoder:useGPU:keepModelLoaded:progressHandler:));

/// Frees the model kept by `keepModelLoaded:YES`. Waits for an in-flight transcription.
+ (void)releaseCachedModel;

@end

NS_ASSUME_NONNULL_END
