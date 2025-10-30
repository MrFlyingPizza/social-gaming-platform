#pragma once

#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Parse.h"
#include "Spec.h"

namespace sg {

    /**
     * @brief Base test fixture providing common file reading and parsing setup.
     */
    class BaseParseTest : public ::testing::Test {
    protected:
        GameSpec spec;

        /**
         * @brief Read entire file contents into a string.
         */
        static std::string readFileContents(const std::string& filePath) {
            std::ifstream fileStream(filePath, std::ios::binary);
            if (!fileStream) {
                ADD_FAILURE() << "Failed to open test data file: " << filePath;
                throw std::runtime_error("Unable to open test data file: " + filePath);
            }
            std::ostringstream buffer;
            buffer << fileStream.rdbuf();
            return buffer.str();
        }

        /**
         * @brief Load and parse a .game file into `spec`.
         * @param gameFilePath Path to the .game source.
         */
        void loadAndParseGameFile(const std::string& gameFilePath) {
            std::string gameSourceText = readFileContents(gameFilePath);
            Parser parser(gameSourceText, spec);
            parser.parse();
            ASSERT_FALSE(spec.config.name.empty())
                << "Parser failed to extract configuration name from: " << gameFilePath;
        }
    };

}  // namespace sg