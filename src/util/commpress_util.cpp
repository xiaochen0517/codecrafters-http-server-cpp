#include <zlib.h>

#include "util/compress_util.hpp"
#include "base/exception.hpp"

std::string CompressUtil::gzip_compress(const std::string &data)
{
    z_stream stream{};
    stream.avail_in = data.size();
    stream.next_in = (Bytef *)data.data();

    // 初始化压缩流（wBits=31 表示 GZIP 格式）
    if (deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 31, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    {
        throw InvalidParameterException("Failed to initialize compression stream");
    }

    std::string output;
    output.resize(deflateBound(&stream, data.size()));

    stream.avail_out = output.size();
    stream.next_out = (Bytef *)output.data();

    if (deflate(&stream, Z_FINISH) != Z_STREAM_END)
    {
        deflateEnd(&stream);
        throw InvalidParameterException("Compression failed");
    }

    size_t compressed_size = stream.total_out;
    deflateEnd(&stream);

    output.resize(compressed_size);
    return output;
}