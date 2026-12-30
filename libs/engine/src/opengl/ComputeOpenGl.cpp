#include <algorithm>
#include <bit>
#include <charconv>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <raylib.h>

#include <OpenGlCompute.h>

#include <core/Assert.h>

#include "engine/Graphics.h"

namespace engine::graphics
{
    namespace
    {
        struct Value
        {
            GLint location = -1;
            GLenum type = 0;
        };

        // Something it's given, and where it looks for it
        struct Given
        {
            GLuint place = 0;
            GLuint id = 0;
        };

        struct Program
        {
            std::map<std::string, Value, std::less<>> values;
            std::map<std::string, Given, std::less<>> textures;
            std::map<std::string, Given, std::less<>> pictures;
            std::map<std::string, Given, std::less<>> buffers;
            std::array<GLint, 3> threads = { 1, 1, 1 }; // In each group
        };

        struct Reader
        {
            GLsync done = nullptr;
            std::size_t size = 0;
        };

        struct Computing
        {
            std::map<GLuint, Program> programs;
            std::map<GLuint, Reader> readers;
            std::map<GLuint, GLenum> formats; // Of pictures
        };

        Computing& getComputing()
        {
            static Computing computing;
            return computing;
        }

        Program* findProgram(GLuint id)
        {
            const auto it = getComputing().programs.find(id);
            return it != getComputing().programs.end() ? &it->second : nullptr;
        }

        void warnOf(const char* pWhat, GLuint id, bool isProgram)
        {
            std::array<char, 1024> words{};
            CORE_ASSERT(pWhat != nullptr);
            isProgram ? glGetProgramInfoLog(id, (GLsizei)words.size() - 1, nullptr, words.data()) : glGetShaderInfoLog(id, (GLsizei)words.size() - 1, nullptr, words.data());
            TraceLog(LOG_WARNING, "SHADER: %s: %s", pWhat, words.data());
        }

        // 0 when there's a mistake in it
        GLuint build(const char* pText)
        {
            const std::array<const char*, 2> parts = { COMPUTE_HEADER, pText };
            GLint isGood = GL_FALSE;
            CORE_ASSERT(pText != nullptr);
            const GLuint shader = glCreateShader(GL_COMPUTE_SHADER);
            glShaderSource(shader, (GLsizei)parts.size(), parts.data(), nullptr);
            glCompileShader(shader);
            glGetShaderiv(shader, GL_COMPILE_STATUS, &isGood);
            if (isGood != GL_TRUE)
            {
                warnOf("Couldn't make a compute shader", shader, false);
                glDeleteShader(shader);
                return 0;
            }
            const GLuint program = glCreateProgram();
            CORE_ASSERT(program != 0);
            glAttachShader(program, shader);
            glLinkProgram(program);
            glDeleteShader(shader);
            glGetProgramiv(program, GL_LINK_STATUS, &isGood);
            if (isGood != GL_TRUE)
            {
                warnOf("Couldn't finish a compute shader", program, true);
                glDeleteProgram(program);
                return 0;
            }
            return program;
        }

        void findValues(GLuint id, Program& program)
        {
            GLint count = 0;
            GLint unit = 0;
            glGetProgramiv(id, GL_ACTIVE_UNIFORMS, &count);
            CORE_ASSERT(count >= 0);
            for (GLint i = 0; i < count; i++)
            {
                std::array<char, 128> letters{};
                GLint size = 0;
                Value value;
                glGetActiveUniform(id, (GLuint)i, (GLsizei)letters.size(), nullptr, &size, &value.type, letters.data());
                std::string name = letters.data();
                name = name.substr(0, name.find('[')); // Arrays are listed by their first
                value.location = glGetUniformLocation(id, name.c_str());
                CORE_ASSERT(!name.empty());
                if (value.type == GL_SAMPLER_2D)
                {
                    glUniform1i(value.location, unit);
                    program.textures[name] = { (GLuint)unit, 0 };
                    unit++;
                }
                else if (value.type == GL_IMAGE_2D)
                {
                    GLint place = 0;
                    glGetUniformiv(id, value.location, &place);
                    program.pictures[name] = { (GLuint)place, 0 };
                }
                else
                {
                    program.values[name] = value;
                }
            }
        }

        // From how tools/build_shaders.py writes them, as only newer cards can be asked
        void findBuffers(std::string_view text, Program& program)
        {
            constexpr std::string_view BEGINNING = "layout(binding = ";
            constexpr std::string_view KIND = " buffer ";
            constexpr std::string_view ENDING = "Block\n";
            for (std::size_t at = text.find(BEGINNING); at != std::string_view::npos; at = text.find(BEGINNING, at + 1))
            {
                const std::string_view line = text.substr(at, text.find('\n', at) + 1 - at);
                const std::size_t kind = line.find(KIND);
                if (kind == std::string_view::npos || !line.ends_with(ENDING))
                {
                    continue;
                }
                const std::size_t first = kind + KIND.size();
                GLuint place = 0;
                const std::from_chars_result read = std::from_chars(line.data() + BEGINNING.size(), line.data() + line.size(), place);
                CORE_ASSERT(read.ec == std::errc());
                program.buffers[std::string(line.substr(first, line.size() - first - ENDING.size()))] = { place, 0 };
            }
            CORE_ASSERT(!text.empty());
        }

        [[nodiscard]] bool give(std::map<std::string, Given, std::less<>>& all, const char* pName, GLuint id)
        {
            CORE_ASSERT(pName != nullptr);
            const auto it = all.find(pName);
            if (it == all.end())
            {
                return false;
            }
            it->second.id = id;
            return true;
        }

        void setValue(const Value& value, const void* pItems, GLsizei count)
        {
            const GLfloat* pFloats = static_cast<const GLfloat*>(pItems);
            const GLint* pWhole = static_cast<const GLint*>(pItems);
            CORE_ASSERT(pItems != nullptr && count > 0);
            switch (value.type)
            {
            case GL_FLOAT:
                glUniform1fv(value.location, count, pFloats);
                break;
            case GL_FLOAT_VEC2:
                glUniform2fv(value.location, count, pFloats);
                break;
            case GL_FLOAT_VEC3:
                glUniform3fv(value.location, count, pFloats);
                break;
            case GL_FLOAT_VEC4:
                glUniform4fv(value.location, count, pFloats);
                break;
            case GL_FLOAT_MAT4:
                glUniformMatrix4fv(value.location, count, GL_FALSE, pFloats);
                break;
            case GL_UNSIGNED_INT:
                glUniform1uiv(value.location, count, static_cast<const GLuint*>(pItems));
                break;
            case GL_INT_VEC2:
                glUniform2iv(value.location, count, pWhole);
                break;
            default:
                CORE_ASSERT(value.type == GL_INT);
                glUniform1iv(value.location, count, pWhole);
                break;
            }
        }

        // Whether it has been given all it needs
        bool bindAll(const Program& program)
        {
            const Computing& computing = getComputing();
            const auto isGiven = [](const std::pair<const std::string, Given>& each) { return each.second.id != 0; };
            for (const std::map<std::string, Given, std::less<>>* pAll : { &program.textures, &program.pictures, &program.buffers })
            {
                if (!CORE_ASSERT(std::all_of(pAll->begin(), pAll->end(), isGiven)))
                {
                    return false;
                }
            }
            for (const std::pair<const std::string, Given>& each : program.textures)
            {
                glActiveTexture(GL_TEXTURE0 + each.second.place);
                glBindTexture(GL_TEXTURE_2D, each.second.id);
            }
            for (const std::pair<const std::string, Given>& each : program.pictures)
            {
                const auto it = computing.formats.find(each.second.id);
                if (!CORE_ASSERT(it != computing.formats.end()))
                {
                    return false;
                }
                glBindImageTexture(each.second.place, each.second.id, 0, GL_FALSE, 0, GL_WRITE_ONLY, it->second);
            }
            for (const std::pair<const std::string, Given>& each : program.buffers)
            {
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, each.second.place, each.second.id);
            }
            return true;
        }

        void unbindAll(const Program& program)
        {
            for (const std::pair<const std::string, Given>& each : program.textures)
            {
                glActiveTexture(GL_TEXTURE0 + each.second.place);
                glBindTexture(GL_TEXTURE_2D, 0);
            }
            CORE_ASSERT(program.threads[0] > 0);
            glActiveTexture(GL_TEXTURE0);
            glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
            glUseProgram(0);
        }
    }

    bool hasCompute()
    {
        static const bool isThere = hasComputeFunctions(); // It's the same for as long as the game runs
        CORE_ASSERT(IsWindowReady());
        return isThere;
    }

    unsigned int makeComputeShader(const char* pText)
    {
        const GLuint id = hasCompute() && CORE_ASSERT(pText != nullptr) ? build(pText) : 0;
        if (id == 0)
        {
            return 0;
        }
        Program& program = getComputing().programs[id];
        glUseProgram(id);
        findValues(id, program);
        findBuffers(pText, program);
        glGetProgramiv(id, GL_COMPUTE_WORK_GROUP_SIZE, program.threads.data());
        glUseProgram(0);
        CORE_ASSERT(program.threads[0] > 0);
        return id;
    }

    void freeComputeShader(unsigned int shader)
    {
        if (getComputing().programs.erase(shader) > 0)
        {
            CORE_ASSERT(shader != 0);
            glDeleteProgram(shader);
        }
    }

    bool setComputeValue(unsigned int shader, const char* pName, const void* pItems, std::size_t itemSize, int count)
    {
        const Program* pProgram = findProgram(shader);
        if (pProgram == nullptr || !CORE_ASSERT(pName != nullptr) || !CORE_ASSERT(itemSize > 0 && count > 0))
        {
            return false;
        }
        const auto it = pProgram->values.find(pName);
        if (it == pProgram->values.end())
        {
            return false;
        }
        glUseProgram(shader);
        setValue(it->second, pItems, count);
        glUseProgram(0);
        return true;
    }

    bool giveBuffer(unsigned int shader, const char* pName, unsigned int buffer)
    {
        Program* pProgram = findProgram(shader);
        return pProgram != nullptr && give(pProgram->buffers, pName, buffer);
    }

    bool giveTexture(unsigned int shader, const char* pName, unsigned int texture)
    {
        Program* pProgram = findProgram(shader);
        return pProgram != nullptr && give(pProgram->textures, pName, texture);
    }

    bool givePicture(unsigned int shader, const char* pName, unsigned int picture)
    {
        Program* pProgram = findProgram(shader);
        return pProgram != nullptr && give(pProgram->pictures, pName, picture);
    }

    void compute(unsigned int shader, const std::array<std::uint32_t, 3>& threads)
    {
        const Program* pProgram = findProgram(shader);
        if (!CORE_ASSERT(pProgram != nullptr) || threads[0] * threads[1] * threads[2] == 0)
        {
            return;
        }
        glUseProgram(shader);
        if (bindAll(*pProgram))
        {
            std::array<GLuint, 3> groups{};
            std::transform(threads.begin(), threads.end(), pProgram->threads.begin(), groups.begin(), [](std::uint32_t all, GLint each) { return (all + (GLuint)each - 1) / (GLuint)each; });
            CORE_ASSERT(groups[0] > 0);
            glDispatchCompute(groups[0], groups[1], groups[2]);
            glMemoryBarrier(GL_ALL_BARRIER_BITS);
        }
        unbindAll(*pProgram);
    }

    unsigned int makeSharedBuffer(const void* pData, std::size_t size)
    {
        if (!hasCompute() || !CORE_ASSERT(size > 0))
        {
            return 0;
        }
        const std::vector<unsigned char> zeros(pData == nullptr ? size : 0);
        GLuint buffer = 0;
        glGenBuffers(1, &buffer);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, buffer);
        glBufferData(GL_SHADER_STORAGE_BUFFER, (GLsizeiptr)size, pData != nullptr ? pData : zeros.data(), GL_DYNAMIC_COPY);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
        CORE_ASSERT(buffer != 0);
        return buffer;
    }

    void updateSharedBuffer(unsigned int buffer, const void* pData, std::size_t offset, std::size_t size)
    {
        if (!CORE_ASSERT(buffer != 0) || !CORE_ASSERT(pData != nullptr || size == 0) || size == 0)
        {
            return;
        }
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, buffer);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, (GLintptr)offset, (GLsizeiptr)size, pData);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }

    void freeSharedBuffer(unsigned int buffer)
    {
        glDeleteBuffers(1, &buffer);
    }

    unsigned int makeComputePicture(Part size, Colors colors)
    {
        if (!hasCompute() || !CORE_ASSERT(size.width > 0 && size.height > 0) || !CORE_ASSERT(colors != Colors::SRGB))
        {
            return 0;
        }
        const GLenum format = colors == Colors::UNBOUNDED ? GL_RGBA16F : GL_RGBA8;
        GLuint picture = 0;
        glGenTextures(1, &picture);
        glBindTexture(GL_TEXTURE_2D, picture);
        // With room for smaller copies too, as smoothWhenShrunk() can't add any later
        const int levels = (int)std::bit_width((unsigned int)std::max(size.width, size.height));
        glTexStorage2D(GL_TEXTURE_2D, levels, format, size.width, size.height);
        for (const GLenum filter : { GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER })
        {
            glTexParameteri(GL_TEXTURE_2D, filter, GL_LINEAR);
        }
        for (const GLenum wrap : { GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T })
        {
            glTexParameteri(GL_TEXTURE_2D, wrap, GL_CLAMP_TO_EDGE);
        }
        glBindTexture(GL_TEXTURE_2D, 0);
        getComputing().formats[picture] = format;
        return picture;
    }

    void freeComputePicture(unsigned int picture)
    {
        getComputing().formats.erase(picture);
        glDeleteTextures(1, &picture);
    }

    unsigned int makeBufferReader(std::size_t size)
    {
        const GLuint reader = makeSharedBuffer(nullptr, size);
        if (reader != 0)
        {
            getComputing().readers[reader] = { nullptr, size };
        }
        return reader;
    }

    void freeBufferReader(unsigned int reader)
    {
        const auto it = getComputing().readers.find(reader);
        if (it != getComputing().readers.end())
        {
            glDeleteSync(it->second.done);
            freeSharedBuffer(reader);
            getComputing().readers.erase(it);
        }
    }

    bool startReadingBuffer(unsigned int reader, unsigned int buffer, std::size_t offset, std::size_t size)
    {
        const auto it = getComputing().readers.find(reader);
        if (it == getComputing().readers.end() || !CORE_ASSERT(buffer != 0) || !CORE_ASSERT(size <= it->second.size))
        {
            return false;
        }
        glBindBuffer(GL_COPY_READ_BUFFER, buffer);
        glBindBuffer(GL_COPY_WRITE_BUFFER, reader);
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, (GLintptr)offset, 0, (GLsizeiptr)size);
        glBindBuffer(GL_COPY_READ_BUFFER, 0);
        glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
        glDeleteSync(it->second.done);
        it->second.done = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
        return it->second.done != nullptr;
    }

    bool finishReadingBuffer(unsigned int reader, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take)
    {
        constexpr GLuint64 LONGEST = 1000000000; // A second
        const auto it = getComputing().readers.find(reader);
        if (it == getComputing().readers.end() || it->second.done == nullptr || !CORE_ASSERT(take != nullptr) || !CORE_ASSERT(size <= it->second.size))
        {
            return false;
        }
        const GLenum state = glClientWaitSync(it->second.done, GL_SYNC_FLUSH_COMMANDS_BIT, waits ? LONGEST : 0);
        if (state != GL_ALREADY_SIGNALED && state != GL_CONDITION_SATISFIED)
        {
            return false;
        }
        glBindBuffer(GL_COPY_READ_BUFFER, reader);
        const void* pFound = glMapBufferRange(GL_COPY_READ_BUFFER, 0, (GLsizeiptr)size, GL_MAP_READ_BIT);
        if (pFound != nullptr)
        {
            take(pFound);
            glUnmapBuffer(GL_COPY_READ_BUFFER);
        }
        glBindBuffer(GL_COPY_READ_BUFFER, 0);
        glDeleteSync(it->second.done);
        it->second.done = nullptr;
        return pFound != nullptr;
    }

    void drawCounted(unsigned int vertexArray, unsigned int counts, std::size_t offset)
    {
        if (!CORE_ASSERT(vertexArray != 0) || !CORE_ASSERT(counts != 0))
        {
            return;
        }
        glBindVertexArray(vertexArray);
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER, counts);
        glDrawArraysIndirect(GL_TRIANGLES, reinterpret_cast<const void*>(offset)); // NOLINT(performance-no-int-to-ptr): not an address, but how far into the buffer
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER, 0);
        glBindVertexArray(0);
    }
}
