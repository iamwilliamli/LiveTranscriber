# Changelog

All notable changes to LiveTranscriber will be documented in this file.

## Unreleased

### Added

- Added saved-recording re-transcription with OpenAI file transcription, with long-form and segmented modes.
- Added OpenAI API key entry in Settings for bring-your-own-key saved-recording transcription, including Keychain storage and key clearing.
- Added speech locale release prompts before switching languages, importing audio, re-transcribing, or starting recording from a deep link when the system language allocation limit is reached.
- Added more detailed Recording Intelligence debug logs for transcript previews, prompt sizes, raw model responses, summaries, tags, and language mismatch retries.

### Changed

- Changed Recording Intelligence availability and generation to use the FoundationModels `.general` use case.
- Changed the iOS 26 Recording Intelligence path to generate semantic notes first, then combine those notes into a final summary instead of asking for JSON directly from the raw transcript.
- Changed iOS 26 summary generation to produce summaries only, without topic tags, to avoid low-quality tag generation from the text fallback path.
- Changed iOS 26 and iOS 27 prompts to infer the output language from the transcript or translated transcript, using the selected language only as a fallback hint.
- Changed iOS 27 structured FoundationModels prompts and `@Guide` descriptions to follow the transcript-derived output language.
- Changed translated transcript analysis so summaries use only fully translated transcript lines instead of mixing translated lines with untranslated original text.
- Updated README and internal design docs to describe the current local live transcription path, optional OpenAI saved-recording transcription, privacy boundary, audio formats, and current Recording Intelligence prompt flow.
- Removed the experimental realtime Whisper live transcription backend.

### Fixed

- Fixed recordings silently stopping after a phone call, Siri, another app taking the microphone, or a media services reset; capture now resumes automatically and shows an "Interrupted" status while waiting.
- Fixed local Whisper live and saved-recording transcription failing in the background by falling back to the CPU, since iOS rejects GPU work from backgrounded apps.
- Fixed live local Whisper retrying a failed chunk in a tight loop, which pinned the CPU and repeated the same error.
- Fixed live local Whisper reloading the model (and its Core ML encoder) for every 8 second chunk; the model now stays loaded for the whole recording and is released when it stops.
- Fixed local Qwen summaries, meeting analysis and recording chat failing in the background by running them on the CPU there, including the KQV and host-tensor ops llama.cpp would otherwise still offload to Metal.
- Fixed SRT and VTT exports of transcripts without timestamps producing an empty file; they now contain one cue spanning the recording.
- Fixed recording search re-reading, re-parsing and re-normalizing every result's transcript from disk on the main thread for each keystroke; parsed lines are now cached per transcript revision.
- Fixed applying a speaker to many consecutive transcript lines re-parsing the whole transcript and re-sorting all speaker segments per line (O(edits x lines)); the batch is now applied in one pass with a binary search for the closest speaker segment.
- Fixed transcript line edits failing with "line missing" for lines after a blank line, because the store counted blank lines in line IDs and the transcript view did not.
- Fixed stopping a recording from the background (Live Activity, Control Center, Siri) being suspended mid-finalization by holding a background task until the file and transcript are finalized.
- Fixed iOS 26 summary generation returning English summaries for Chinese semantic notes by adding explicit expected-output-language prompts, language-script validation, and a retry path.
- Fixed poor iOS 26 FoundationModels summaries caused by schema/JSON-style prompting that copied or lightly rewrote noisy ASR text.
- Fixed the iOS 26 runtime dyld crash caused by iOS 27 structured FoundationModels symbols by isolating `@Generable` and `respond(...generating:)` usage in the iOS 27-only helper framework loaded behind an availability check.
- Fixed analysis of translated transcripts so the generated summary follows the translated transcript language instead of the original recording language.
- Fixed language switching/import/re-transcription flows that could fail with "too many allocated locales" by prompting the user to release older speech locales first.
- Fixed privacy and diagnostics UI copy so it reflects whether the selected transcription backend is local Apple Speech or optional OpenAI cloud transcription.
