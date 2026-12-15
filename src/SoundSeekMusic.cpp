#include "SoundInf.hpp"
#include "SoundStream.hpp"

namespace th20 {

void SoundInf::seek_music(double seconds) {
    CStreamingSound* playing_stream = stream;
    playing_stream->seek_seconds(seconds);
}
} // namespace th20
