#include <editor/Editor.h>

// The editor, with the name of a project to open, or nothing for the last one
int main(int count, char** pArguments)
{
    return editor::runEditor(count > 1 ? pArguments[1] : "");
}
