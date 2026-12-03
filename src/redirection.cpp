#include "redirection.hpp"

#include <cstdio>
#include <fcntl.h>
#include <iostream>
#include <unistd.h>

namespace
{
class FileDescriptor
{
public:
    explicit FileDescriptor(int descriptor) : descriptor_(descriptor)
    {
    }

    ~FileDescriptor()
    {
        if (descriptor_ >= 0 && close(descriptor_) < 0)
        {
            perror("close redirection file");
        }
    }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    int get() const
    {
        return descriptor_;
    }

    void release()
    {
        descriptor_ = -1;
    }

private:
    int descriptor_;
};

bool redirectDescriptor(int source, int destination, const char* operation)
{
    if (dup2(source, destination) < 0)
    {
        perror(operation);
        return false;
    }
    return true;
}
}

bool Redirection::apply(const Command& command) const
{
    if (!command.inputFile.empty())
    {
        FileDescriptor input(open(command.inputFile.c_str(), O_RDONLY));
        if (input.get() < 0)
        {
            perror("open input file");
            return false;
        }
        if (!redirectDescriptor(input.get(), STDIN_FILENO, "dup2 input file"))
        {
            return false;
        }
        if (input.get() == STDIN_FILENO)
        {
            input.release();
        }
    }

    if (!command.outputFile.empty())
    {
        const int flags = O_WRONLY | O_CREAT |
            (command.append ? O_APPEND : O_TRUNC);
        FileDescriptor output(open(command.outputFile.c_str(), flags, 0644));
        if (output.get() < 0)
        {
            perror("open output file");
            return false;
        }
        if (!redirectDescriptor(output.get(), STDOUT_FILENO,
                                "dup2 output file"))
        {
            return false;
        }
        if (output.get() == STDOUT_FILENO)
        {
            output.release();
        }
    }

    return true;
}
