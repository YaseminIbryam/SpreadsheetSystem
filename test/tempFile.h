#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

class TempCsvFile
{
private:
    fs::path path_;

public:
    explicit TempCsvFile(const std::string &name)
        : path_(fs::temp_directory_path() / name)
    {
        fs::remove(path_);
    }

    ~TempCsvFile()
    {
        std::error_code ec;
        fs::remove(path_, ec);
    }

    const fs::path &path() const { return path_; }

    void writeRaw(const std::string &content) const
    {
        std::ofstream out(path_, std::ios::binary);
        out << content;
    }

    std::string readRaw() const
    {
        std::ifstream in(path_, std::ios::binary);
        return std::string(
            std::istreambuf_iterator<char>(in),
            std::istreambuf_iterator<char>());
    }
};
