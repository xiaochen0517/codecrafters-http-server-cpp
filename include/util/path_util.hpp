#ifndef HTTP_PATH_UTIL_HPP
#define HTTP_PATH_UTIL_HPP

#include <string>
#include <vector>
#include <filesystem>

#include "base/exception.hpp"
#include "util/str_util.hpp"

namespace PathUtil
{
  // 分割路径为各个段
  static std::vector<std::string> split_url_path(const std::string &path)
  {
    if (path.empty() || !StrUtil::starts_with(path, "/"))
    {
      throw InvalidParameterException("Invalid path: " + path);
    }
    std::vector<std::string> path_segments;
    if (path != "/")
    {
      path_segments = StrUtil::split(path, "/");
      path_segments.erase(path_segments.begin()); // 移除第一个空字符串
    }
    return path_segments;
  }

  static std::string append_paths(const std::string &directory, const std::vector<std::string> &paths)
  {
    std::filesystem::path full_path(directory);
    for (const auto &p : paths)
    {
      full_path.append(p);
    }
    return full_path.string();
  }
} // namespace PathUtil

#endif // HTTP_PATH_UTIL_HPP