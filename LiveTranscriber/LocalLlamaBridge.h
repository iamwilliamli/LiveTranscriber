#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface LocalLlamaBridge : NSObject

+ (nullable NSString *)generateTextWithModelAtPath:(NSString *)modelPath
                                      systemPrompt:(NSString *)systemPrompt
                                        userPrompt:(NSString *)userPrompt
                                         maxTokens:(NSInteger)maxTokens
                                     contextTokens:(NSInteger)contextTokens
                                       temperature:(float)temperature
                                              topP:(float)topP
                                             error:(NSError * _Nullable * _Nullable)error
    NS_SWIFT_NAME(generateText(withModelAtPath:systemPrompt:userPrompt:maxTokens:contextTokens:temperature:topP:));

/// Same as above, but lets the caller keep all layers on the CPU. iOS rejects Metal
/// work from a backgrounded app, so pass `useGPU = NO` while the app is in the background.
+ (nullable NSString *)generateTextWithModelAtPath:(NSString *)modelPath
                                      systemPrompt:(NSString *)systemPrompt
                                        userPrompt:(NSString *)userPrompt
                                         maxTokens:(NSInteger)maxTokens
                                     contextTokens:(NSInteger)contextTokens
                                       temperature:(float)temperature
                                              topP:(float)topP
                                            useGPU:(BOOL)useGPU
                                             error:(NSError * _Nullable * _Nullable)error
    NS_SWIFT_NAME(generateText(withModelAtPath:systemPrompt:userPrompt:maxTokens:contextTokens:temperature:topP:useGPU:));

@end

NS_ASSUME_NONNULL_END
