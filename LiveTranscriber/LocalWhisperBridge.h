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

/// Same as above, but lets the caller disable Metal. iOS does not allow GPU work
/// from a backgrounded app, so callers pass `useGPU = NO` while the app is in the
/// background (for example while recording with the screen locked).
+ (nullable NSArray<LocalWhisperBridgeSegment *> *)transcribeSamples:(NSData *)samples
                                                           modelPath:(NSString *)modelPath
                                                        languageCode:(NSString *)languageCode
                                                    useCoreMLEncoder:(BOOL)useCoreMLEncoder
                                                              useGPU:(BOOL)useGPU
                                                     progressHandler:(nullable LocalWhisperBridgeProgressHandler)progressHandler
                                                               error:(NSError **)error
    NS_SWIFT_NAME(transcribeSamples(_:modelPath:languageCode:useCoreMLEncoder:useGPU:progressHandler:));

@end

NS_ASSUME_NONNULL_END
