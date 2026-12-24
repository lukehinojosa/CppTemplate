#include <editor/Editor.h>

// Built into each game's <name>_editor program, whose main() then opens the editor where it would have started the game
namespace
{
    editor::Editor& getEditor()
    {
        static editor::Editor editor({ EDITOR_GAME, EDITOR_FOLDER });
        return editor;
    }

    class Start
    {
    public:
        Start()
        {
            engine::setGameHost(&getEditor());
        }
    };

    const Start START;
}
