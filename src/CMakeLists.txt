add_library(CoreLogic STATIC
    TTextLink.cpp
    TText.cpp
    LlamaWrapper.cpp
    TParagraph.cpp
    TWord.cpp
    TLetter.cpp
    TColor.cpp
    FileListHandler.cpp
    IListHandler.cpp
    ParserTxt.cpp
)

target_link_libraries(CoreLogic PUBLIC project_includes)
target_link_libraries(CoreLogic PRIVATE llama)
target_link_libraries(CoreLogic PUBLIC Qt6::Core)
set_target_properties(CoreLogic PROPERTIES POSITION_INDEPENDENT_CODE ON)