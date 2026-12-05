/* ======================================================================================
 * Library       : vhlibfsys
 * Description   : A small C++17 filesystem helper library with 64-bit binary file I/O.
 * Revision      : 0.1.4
 * Source        : https://github.com/vigatron/vhlibfsys
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/vhfsys.hpp
 * Content size  : 4770
 * Date / Time   : 05-12-2026 18:08:03
 * MD5           : aba2dca2c74a61290f5b68a5451366d6
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

/**
 * @brief Stateless filesystem helper class.
 *
 * @details
 * Provides static helpers for file/directory existence checks, recursive directory creation,
 * whole-file read/write to/from std::vector<uint8_t>, and filename extraction.
 */
class VHFSYS
{
public:
    /**
     * @brief Error/result code type.
     */
    using verr = std::uint32_t;

    /**
     * @brief Successful result code.
     */
    static constexpr verr vok = 0;

    /**
     * @brief Returns the supplied result code.
     * @param x Result code to return.
     * @return x.
     */
    static constexpr verr verror(verr x) noexcept { return x; }

    /**
     * @brief Checks whether the specified path refers to an existing file.
     * @details Returns true if path exists and is not a directory. Does not require regular file.
     * @param filename Path to the file.
     * @return true if exists and not directory, false otherwise.
     */
    static bool FileExist(const std::string &filename) noexcept;

    /**
     * @brief Checks whether the specified path refers to an existing directory.
     * @param dirpath Path to the directory.
     * @return true if exists and is directory, false otherwise.
     */
    static bool DirExist(const std::filesystem::path &dirpath) noexcept;

    /**
     * @brief Checks whether the specified directory path exists.
     * @param dirpath Directory path as a string.
     * @return true if exists and is directory, false otherwise.
     */
    static bool DirExist(const std::string &dirpath) noexcept;

    /**
     * @brief Creates a directory and any missing parent directories.
     * @param dirpath Path to the directory to create.
     * @return 0 if directory exists or created successfully, error code otherwise.
     */
    static verr CreateNestedDir(const std::string &dirpath) noexcept;

    /**
     * @brief Removes a directory and all its contents recursively.
     * @details An empty path is treated as an error. A non-existent path is treated as success.
     *          For safety the following paths are rejected before any filesystem access:
     *          filesystem roots ("/", "C:\\", "C:", "\\\\server\\share"), ".", "..",
     *          any path whose normalized form contains a ".." component or collapses to a
     *          root, and the current working directory.
     * @param dirpath Path to the directory to remove.
     * @return vok on success, error code otherwise.
     */
    static verr RemoveNestedDir(const std::string &dirpath) noexcept;

    /**
     * @brief Reads the entire contents of a file into a byte vector.
     * @param filename Path to the input file.
     * @return Vector with file data, or empty vector on error/empty file.
     */
    static std::vector<std::uint8_t> ReadVectorFromFile(const std::string &filename) noexcept;

    /**
     * @brief Writes byte vector to a file, creating parent directories if needed.
     * @param filename Path to the output file.
     * @param data Data to write.
     * @return 0 on success, 1 on empty filename/dir creation failure, 2 if cannot open file, 3 on write/close failure.
     */
    static verr WriteVectorToFile(const std::string &filename, const std::vector<std::uint8_t> &data) noexcept;

    /**
     * @brief Extracts the filename component from a path string.
     * @details Supports both forward slashes '/' and backslashes '\\'.
     * @param fullPathFileName Full or relative path to process.
     * @return Filename component, or empty string if ends with separator or input empty.
     */
    static std::string ExtractFilename(const std::string &fullPathFileName) noexcept;

    /**
     * @brief Extracts the extension from a file name or path.
     * @details The extension is the part after the last dot in the final path component,
     *          returned without the leading dot. Both forward slashes '/' and backslashes
     *          '\\' are treated as separators on every platform, matching ExtractFilename().
     *          The extension case is preserved and no filesystem access is performed.
     *          A leading dot does not denote an extension (".bashrc" -> ""), a trailing dot
     *          yields an empty result ("file." -> ""), and only the last extension is
     *          returned ("archive.tar.gz" -> "gz").
     * @param filename File name or full/relative path to process.
     * @return Extension without the leading dot, or an empty string if the name has no
     *         extension, the input is empty, or the path ends with a separator.
     * @note The path is not checked against the filesystem.
     */
    static std::string ExtractFileExt(const std::string &filename) noexcept;
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhlibfsys
 * File             : src/vhfsys.hpp
 * Revision         : 0.1.4
 * Content size     : 4770
 * Date / Time      : 05-12-2026 18:08:03
 * MD5              : aba2dca2c74a61290f5b68a5451366d6
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */