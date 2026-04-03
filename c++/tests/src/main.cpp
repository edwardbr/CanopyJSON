// Copyright (c) 2026 Edward Boggis-Rolfe All rights reserved.

#include <cstdio>
#include <cstring>

#include "json_test_impl.h"

// ---------------------------------------------------------------------------
// Minimal test runner — no external test framework dependency.
// Returns 0 if all tests pass, 1 on the first failure.
// ---------------------------------------------------------------------------

int main()
{
    json_test::json_test_impl impl;
    int result;

    // --- test_json_objects --------------------------------------------------

    result = impl.test_json_objects();
    if (result != 0)
    {
        std::fprintf(stderr, "FAILED  test_json_objects (returned %d)\n", result);
        return 1;
    }
    std::printf("PASSED  test_json_objects\n");

    // --- test_json_serialisation --------------------------------------------

    {
        // Null roundtrip
        json::v1::object in(nullptr);
        json::v1::object out;
        result = impl.test_json_serialisation(in, out);
        if (result != 0 || out != in)
        {
            std::fprintf(stderr, "FAILED  test_json_serialisation/null (returned %d)\n", result);
            return 1;
        }

        // String roundtrip
        in = json::v1::object(std::string("hello"));
        out = json::v1::object(nullptr);
        result = impl.test_json_serialisation(in, out);
        if (result != 0 || out != in)
        {
            std::fprintf(stderr, "FAILED  test_json_serialisation/string (returned %d)\n", result);
            return 1;
        }

        // Number roundtrip
        in = json::v1::object(42L);
        out = json::v1::object(nullptr);
        result = impl.test_json_serialisation(in, out);
        if (result != 0 || out != in)
        {
            std::fprintf(stderr, "FAILED  test_json_serialisation/number (returned %d)\n", result);
            return 1;
        }

        // Map roundtrip
        json::v1::map m;
        m.emplace("key", json::v1::object("value"));
        in = json::v1::object(m);
        out = json::v1::object(nullptr);
        result = impl.test_json_serialisation(in, out);
        if (result != 0 || out != in)
        {
            std::fprintf(stderr, "FAILED  test_json_serialisation/map (returned %d)\n", result);
            return 1;
        }
    }
    std::printf("PASSED  test_json_serialisation\n");

    // --- simple_database_test -----------------------------------------------

    result = impl.simple_database_test("test_app");
    if (result != 0)
    {
        std::fprintf(stderr, "FAILED  simple_database_test (returned %d)\n", result);
        return 1;
    }
    std::printf("PASSED  simple_database_test\n");

    std::printf("\nAll tests passed.\n");
    return 0;
}
