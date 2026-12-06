#include "../cOMS/ui/UITheme.cpp"
#include "../cOMS/system/Console.h"
#include "../cOMS/ui/UILayout.cpp"
#include "../cOMS/utils/StringUtils.h"

UITheme* themes;
UILayout* layouts;
int theme_index = 0;
int layout_index = 0;

void build_theme(const char* path, RingMemory* const ring) {
    UITheme theme = {0};
    theme.data_size = 5 * MEGABYTE;
    theme.data = memory_get(ring, theme.data_size, alignof(size_t));

    theme_from_file_txt(&theme, path, ring);

    FileBody output = {0};
    output.content = memory_get(ring, 5 * MEGABYTE, alignof(size_t));
    output.size = theme_to_data(&theme, output.content);

    char new_path[PATH_MAX_LENGTH];
    str_replace(path, ".themetxt", ".themebin", new_path);
    file_write(new_path, &output);
}

// .layouttxt -> .layoutbin: the parsed layout (@see UILayoutBin.h)
// The elements are created when the layout is loaded (theme styles + language strings of the application)
void build_layout(const char* path, const char* output_path, RingMemory* const ring) {
    FileBody input = {0};
    file_read(path, &input, ring);
    ASSERT_TRUE(input.size);

    const int32 line_count = ui_document_line_count((const char *) input.content, (int32) input.size);
    byte* const doc_memory = memory_get(ring, ui_document_memory_size(line_count), sizeof(size_t));

    UIDocument doc;
    ui_document_parse(&doc, (const char *) input.content, (int32) input.size, doc_memory);

    // The hash of the text file identifies the original (the user copies detect a changed original)
    const uint64 source_hash = ui_layout_bin_source_hash(input.content, input.size);

    // No data section: the default values of the data elements are part of the document
    const int32 capacity = ui_layout_bin_size(&doc, NULL, 0);
    FileBody output = {0};
    output.content = memory_get(ring, capacity, alignof(size_t));
    const int32 size = ui_layout_bin_write(&doc, source_hash, NULL, 0, output.content, capacity);
    ASSERT_TRUE(size > 0);
    output.size = size;

    // Default: next to the text file
    char new_path[PATH_MAX_LENGTH];
    if (output_path) {
        str_copy(new_path, output_path);
    } else {
        str_replace(path, ".layouttxt", ".layoutbin", new_path);
    }

    file_write(new_path, &output);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        eprintf_fast("Usage: %s <input> [output (layouts only, default: next to the input)]\n", argv[0]);
        return EXIT_FAILURE;
    }

    print_fast(simple_string_literal<const char>("Generating theme/layout...\n"));

    RingMemory memory_volatile = {0};
    ring_alloc(&memory_volatile, MEGABYTE * 11, MEGABYTE * 11);

    char* extension = str_right(argv[1], '.');

    char argv_path[PATH_MAX_LENGTH];
    relative_to_absolute(argv[1], argv_path);

    if (str_compare(extension, ".themetxt", sizeof(".themetxt") - 1) == 0) {
        build_theme(argv_path, &memory_volatile);
        printf_fast("\x1b[32mCreated theme %s\x1b[0m\n", argv_path);
    } else if (str_compare(extension, ".layouttxt", sizeof(".layouttxt") - 1) == 0) {
        char output_path[PATH_MAX_LENGTH];
        if (argc > 2) {
            relative_to_absolute(argv[2], output_path);
        }

        build_layout(argv_path, argc > 2 ? output_path : NULL, &memory_volatile);
        printf_fast("\x1b[32mCreated layout %s\x1b[0m\n", argc > 2 ? output_path : argv_path);
    } else {
        printf_fast("\x1b[31mUnsupported file extension %s\x1b[0m\n", argv_path);
    }

    return 0;
}
