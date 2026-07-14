#include "endian_io.h"
#include <string>
#include <ostream>


namespace little_endian_io {
    std::ostream& write_word(std::ostream& output_stream, int value, unsigned size) {
        for (unsigned int i = 0; i < size; i++) {
            unsigned int lsb = value & 0x000000FF;
            unsigned char extracted_lsb = lsb;
            output_stream.write(reinterpret_cast<char*>(&extracted_lsb), 1);
            value = value >> 8;
        }
        return output_stream;
    }
    std::ostream& write_4_bytes(std::ostream& output_stream, int value) {
        unsigned size = 4;
        write_word(output_stream, value, size);
        return output_stream;
    }
    std::ostream& write_3_bytes(std::ostream& output_stream, int value) {
        unsigned size = 3;
        write_word(output_stream, value, size);
        return output_stream;
    }
    std::ostream& write_2_bytes(std::ostream& output_stream, int value) {
        unsigned size = 2;
        write_word(output_stream, value, size);
        return output_stream;
    }
    std::ostream& write_1_bytes(std::ostream& output_stream, int value) {
        unsigned size = 1;
        write_word(output_stream, value, size);
        return output_stream;
    }
}

namespace big_endian_io {
    std::ostream& write_string(std::ostream& output_stream, const std::string& value) {
        output_stream << value;
        return output_stream;
    }
}

