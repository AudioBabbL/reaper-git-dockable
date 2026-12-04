#include "toolbar_icons_data.h"

#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>

#include "reaper_api.h"

namespace toolbar_icons
{

namespace
{

std::string dataRoot()
{
  if (!GetResourcePath) return {};
  const char *resource = GetResourcePath();
  if (!resource || !*resource) return {};
  return (std::filesystem::path(resource) / "Data").string();
}

bool fileMatches(const std::filesystem::path &path, unsigned int size)
{
  std::error_code error;
  if (!std::filesystem::is_regular_file(path, error)) return false;
  const auto existing = std::filesystem::file_size(path, error);
  return !error && existing == static_cast<std::uintmax_t>(size);
}

bool writeFile(const std::filesystem::path &path, const unsigned char *data, unsigned int size)
{
  std::error_code error;
  std::filesystem::create_directories(path.parent_path(), error);
  FILE *file = nullptr;
#ifdef _WIN32
  fopen_s(&file, path.string().c_str(), "wb");
#else
  file = std::fopen(path.string().c_str(), "wb");
#endif
  if (!file) return false;
  const std::size_t written = std::fwrite(data, 1, size, file);
  std::fclose(file);
  return written == size;
}

} // namespace

void installToResourcePath()
{
  const std::string root = dataRoot();
  if (root.empty()) return;

  for (int i = 0; i < kFileCount; ++i)
  {
    const EmbeddedFile &file = kFiles[i];
    if (!file.relativePath || !file.data || file.size == 0) continue;
    const std::filesystem::path dest = std::filesystem::path(root) / file.relativePath;
    if (fileMatches(dest, file.size)) continue;
    writeFile(dest, file.data, file.size);
  }
}

} // namespace toolbar_icons
