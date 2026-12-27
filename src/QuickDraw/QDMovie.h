// The first slice of the QuickTime movie shim over AVFoundation (the engine imports about 150 Movie, Track and Media
// calls, see `nm -u`): NewMovieFromFile, GetMovieDuration and GetMovieTimeScale, GetMovieNaturalBoundsRect,
// SetMovieBox, SetMovieGWorld, SetMovieTimeValue, MoviesTask (draws the frame at the current time into the GWorld) and
// the track counts by type. Times are QuickTime time values in the movie's time scale (600 here, QuickTime's default
// for new movies).
#ifndef QDMOVIE_H
#define QDMOVIE_H
#include "QDGWorld.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { QDMovieNoErr = 0, QDMovieParamErr = -50, QDMovieNoMovie = -2010, QDMovieIOErr = -36 };
enum { QDMovieTimeScale = 600 };
#ifndef QD_FOURCC
#define QD_FOURCC(a, b, c, d) (((uint32_t)(a) << 24) | ((uint32_t)(b) << 16) | ((uint32_t)(c) << 8) | (uint32_t)(d))
#endif

typedef struct QDMovie QDMovie;

QDMovie *QDMovieOpenFile(const char *path); // NewMovieFromFile: NULL when AVFoundation cannot read the file
void QDMovieDispose(QDMovie *movie);        // DisposeMovie
int32_t QDMovieGetTimeScale(const QDMovie *movie);
int32_t QDMovieGetDuration(const QDMovie *movie);                  // in the time scale
int QDMovieGetNaturalBounds(const QDMovie *movie, QDRect *bounds); // (0, 0, width, height) of the first video track
// The number of tracks of a media type: 'vide', 'soun' (others count 0), GetMovieIndTrackType's count.
int QDMovieTrackCount(const QDMovie *movie, uint32_t mediaType);
int QDMovieSetBox(QDMovie *movie,
                  const QDRect *box); // where the frame is drawn in the GWorld (default: the natural bounds)
int QDMovieSetGWorld(QDMovie *movie, QDGWorld *world);
int QDMovieSetTime(QDMovie *movie, int32_t timeValue); // clamped to 0...duration
int32_t QDMovieGetTime(const QDMovie *movie);
// Playing: StartMovie, StopMovie, SetMovieRate and GetMovieRate (a Fixed number: 0x10000 is normal speed, 0 stopped,
// negative backwards), GoToBeginningOfMovie, IsMovieDone and looping (the movie's loop flag). MoviesTask advances the
// time by the clock's elapsed seconds times the rate, stops at either end (or wraps when looping), and then draws as
// below.
enum { QDMovieRateNormal = 0x10000 };
int QDMovieStart(QDMovie *movie); // rate normal
int QDMovieStop(QDMovie *movie);  // rate 0
int QDMovieSetRate(QDMovie *movie, int32_t rate);
int32_t QDMovieGetRate(const QDMovie *movie);
int QDMovieGoToBeginning(QDMovie *movie); // time 0
int QDMovieIsDone(const QDMovie *movie);  // at the end of a movie that is not looping
int QDMovieSetLooping(QDMovie *movie, int looping);
// Sound: a movie with an audio track plays it through AVPlayer alongside the frames, following the rate, the time and
// the loop flag (it stops at the ends with the movie, and MoviesTask re-seeks it when it has drifted more than a fifth
// of a second from the movie's time). SetMovieVolume and GetMovieVolume are 8.8 fixed numbers: 0x0100 full volume (the
// default), 0 silent, above 0x0100 clamped to full.
enum { QDMovieVolumeFull = 0x0100 };
int QDMovieSetVolume(QDMovie *movie, int16_t volume);
int16_t QDMovieGetVolume(const QDMovie *movie);
// The audio player's rate and its time in the time scale (-1 for no audio), for the tests and the host's meters.
float QDMovieAudioRate(const QDMovie *movie);
int32_t QDMovieAudioTime(const QDMovie *movie);
// Tracks and media (GetMovieIndTrack, GetMovieTrack, GetTrackMedia, GetMediaTimeScale, GetMediaDuration,
// GetTrackDuration, GetTrackDimensions, GetTrackEnabled and SetTrackEnabled): the tracks of a movie in file order, each
// with the movie-scale duration of the track and the time scale and duration of its media. A track belongs to its movie
// and goes away with it. A disabled video track is not drawn by MoviesTask and a disabled audio track is muted.
typedef struct QDTrack QDTrack;
int QDMovieTrackTotal(const QDMovie *movie);                      // GetMovieTrackCount: every track
QDTrack *QDMovieIndTrack(const QDMovie *movie, int index);        // GetMovieIndTrack, 1 based; NULL when out of range
QDTrack *QDMovieTrackByID(const QDMovie *movie, int32_t trackID); // GetMovieTrack
int32_t QDTrackID(const QDTrack *track);
uint32_t QDTrackMediaType(const QDTrack *track); // 'vide', 'soun', or the media's own type ('text', 'tmcd', ...)
int32_t QDTrackDuration(const QDTrack *track);   // in the movie's time scale
int32_t QDMediaTimeScale(const QDTrack *track);  // GetMediaTimeScale of the track's media
int32_t QDMediaDuration(const QDTrack *track);   // in the media's own time scale
int QDTrackDimensions(const QDTrack *track, double *width,
                      double *height); // a video track's size (paramErr for others)
int QDTrackSetEnabled(QDTrack *track, int enabled);
int QDTrackGetEnabled(const QDTrack *track);
// Samples (GetMediaSampleCount, GetMediaSample, TimeToSampleNum): a track's compressed samples in decode order, read
// once through a passthrough AVAssetReader and kept in memory (at most QDMovieMaxSampleBytes per track: a larger track
// reports paramErr and a count of 0), with each sample's time and duration in the media's time scale. Sample numbers
// are 1 based as in QuickTime.
enum { QDMovieMaxSampleBytes = 64 * 1024 * 1024 };
int32_t QDMediaSampleCount(QDTrack *track);
int QDMediaGetSample(QDTrack *track, int32_t sampleNum, const uint8_t **data, size_t *size, int32_t *mediaTime,
                     int32_t *duration);
int32_t QDMediaTimeToSampleNum(QDTrack *track,
                               int32_t mediaTime); // the sample showing at that media time; 0 when out of range
// GetMediaSampleDescription: the codec of the track's samples as QuickTime names it ('avc1', 'jpeg', 'mp4v' for video;
// 'aac ', 'lpcm', 'ima4' for sound) and what the codec says about them: a video track's width, height and depth, a
// sound track's rate, channels and bits.
typedef struct {
    uint32_t format;
    int16_t width, height, depth;     // video (0 for sound)
    double sampleRate;                // sound (0 for video)
    int16_t channels, bitsPerChannel; // sound; AAC and other compressed formats report 0 bits
} QDSampleDescription;
int QDMediaGetSampleDescription(const QDTrack *track, QDSampleDescription *description);
// The clock MoviesTask reads, in seconds (the default is the host's). Tests give it a fake one; NULL restores the
// default.
void QDMovieSetClock(double (*clock)(void));
// MoviesTask: draws the video frame at the current time, scaled into the box, over the GWorld. movieNoMovie... paramErr
// without a GWorld.
int QDMovieTask(QDMovie *movie);

// Making movies: what the export path does with NewMovie, NewMovieTrack, NewTrackMedia, BeginMediaEdits,
// AddMediaSample, EndMediaEdits, InsertMediaIntoTrack and FlattenMovie, as one writer: frames from GWorlds with a
// duration in ticks of the movie time scale, written as an H.264 QuickTime movie. Frames are encoded as they are added,
// so the writer is for in-order appends; finish it to get a playable file.
typedef struct QDMovieWriter QDMovieWriter;
// A movie file of width x height pixels at `path` (replaced if it exists). NULL on failure.
QDMovieWriter *QDMovieWriterNew(const char *path, int width, int height);
// Gives the movie a sound track from an audio file (any format AVFoundation reads, played from the movie's start; what
// runs past the end of the pictures is cut). Only before the first frame: paramErr afterwards, or when the file has no
// audio.
int QDMovieWriterSetSoundFile(QDMovieWriter *writer, const char *path);
// Appends the GWorld's pixels (they must cover width x height; the top-left part is used) shown for `ticks` ticks
// (1/600 s).
int QDMovieWriterAddFrame(QDMovieWriter *writer, QDGWorld *world, int32_t ticks);
int32_t QDMovieWriterDuration(const QDMovieWriter *writer); // the ticks added so far
// Finishes the file and frees the writer (also when it fails); returns noErr, or ioErr when the file could not be
// completed. A writer with no frames gives movieNoMovie.
int QDMovieWriterFinish(QDMovieWriter *writer);

// Movie editing. The Toolbox edits a movie in memory (CutMovieSelection, InsertMovieSegment, DeleteMovieSegment); here
// each edit builds a new movie file from the source(s) without re-encoding, in time scale units. paramErr for a range
// outside the movie, an empty range or a path that cannot be written; the output replaces any file already there. out =
// the part of `src` from `start` for `duration`.
int QDMovieCopySegmentToFile(QDMovie *src, int32_t start, int32_t duration, const char *outPath);
// out = `src` without the part from `start` for `duration` (the Toolbox's DeleteMovieSegment).
int QDMovieDeleteSegmentToFile(QDMovie *src, int32_t start, int32_t duration, const char *outPath);
// out = `dst` with `from`'s `srcStart` for `srcDuration` inserted at `at` (the Toolbox's InsertMovieSegment).
int QDMovieInsertSegmentToFile(QDMovie *dst, int32_t at, QDMovie *from, int32_t srcStart, int32_t srcDuration,
                               const char *outPath);

#ifdef __cplusplus
}
#endif
#endif
