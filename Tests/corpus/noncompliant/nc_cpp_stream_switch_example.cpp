/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_switch_example.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 non-compliant — MISRA C++:2023 Rule 30.0.2, a read and a write on one file stream
 * with no positioning call between them. A file stream keeps one position for its input
 * and its output, and the guideline asks for seekg, seekp, tellg, tellp, pubseekoff or
 * pubseekpos wherever it switches from one to the other.
 *
 * The standard's own shape first, in envy-ast's words: a line written, the stream
 * flushed, and the line read back -- a flush of the stream is not a positioning call,
 * so the read is reported. Then a write after a read, through the extraction operator,
 * through getline and through put; a read after write and read members; a read after
 * std::endl, which writes; and a read after flush(), which is not positioning either.
 * The finding is at the operation that switches direction.
 */
#include <cstdint>
#include <fstream>
#include <string>

namespace corpus
{
void written_then_read()
{
    std::fstream f{ "greeting.txt" };
    f << "greetings\n" << std::flush;
    std::string line{};
    static_cast<void>(std::getline(f, line));   //@ R478
}

void read_then_written(std::int32_t value)
{
    std::fstream f{ "numbers.txt" };
    std::int32_t stored = 0;
    f >> stored;
    f << (stored + value);   //@ R478
}

void line_then_put()
{
    std::fstream f{ "letters.txt" };
    std::string  line{};
    static_cast<void>(std::getline(f, line));
    static_cast<void>(f.put('x'));   //@ R478
}

void members(char* buffer)
{
    std::fstream f{ "block.bin" };
    static_cast<void>(f.write(buffer, 4));
    static_cast<void>(f.read(buffer, 4));   //@ R478
}

void after_end_of_line()
{
    std::fstream f{ "log.txt" };
    f << std::endl;
    static_cast<void>(f.get());   //@ R478
}

void after_flush(std::int32_t value)
{
    std::fstream f{ "count.txt" };
    f << value;
    static_cast<void>(f.flush());
    std::int32_t back = 0;
    f >> back;   //@ R478
}
} // namespace corpus
