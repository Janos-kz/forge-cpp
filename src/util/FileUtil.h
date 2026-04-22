#pragma once

#include <string>
#include <vector>

namespace forge {

class FileUtil {
public:
    // Check if file/directory exists
    static bool exists(const std::string& path);
    static bool isFile(const std::string& path);
    static bool isDirectory(const std::string& path);

    // Read entire file to string
    static std::string readFileToString(const std::string& filename);

    // Write string to file
    static bool writeStringToFile(const std::string& filename, const std::string& content);

    // List files in directory
    static std::vector<std::string> listFiles(const std::string& directory, const std::string& extension = "");

    // Get file extension
    static std::string getExtension(const std::string& filename);

    // Get base name without extension
    static std::string getBaseName(const std::string& filename);

    // Get directory path
    static std::string getDirectory(const std::string& filepath);

    // Join paths
    static std::string joinPath(const std::string& base, const std::string& relative);

    // Create directory (including parent directories)
    static bool createDirectory(const std::string& path);

    // Get file size
    static size_t getFileSize(const std::string& filename);
};

} // namespace forge
