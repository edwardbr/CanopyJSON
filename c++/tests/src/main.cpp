// Copyright (c) 2026 Edward Boggis-Rolfe All rights reserved.

#include <gtest/gtest.h>

#include "json_test_impl.h"

namespace json_test
{

    TEST(JsonObjects, AllChecks)
    {
        json_test_impl impl;
        ASSERT_EQ(0, impl.test_json_objects());
    }

    TEST(JsonSerialisation, NullRoundtrip)
    {
        json_test_impl impl;
        json::v1::object in(nullptr);
        json::v1::object out;
        ASSERT_EQ(0, impl.test_json_serialisation(in, out));
        ASSERT_EQ(in, out);
    }

    TEST(JsonSerialisation, StringRoundtrip)
    {
        json_test_impl impl;
        json::v1::object in(std::string("hello"));
        json::v1::object out;
        ASSERT_EQ(0, impl.test_json_serialisation(in, out));
        ASSERT_EQ(in, out);
    }

    TEST(JsonSerialisation, NumberRoundtrip)
    {
        json_test_impl impl;
        json::v1::object in(42L);
        json::v1::object out;
        ASSERT_EQ(0, impl.test_json_serialisation(in, out));
        ASSERT_EQ(in, out);
    }

    TEST(JsonSerialisation, MapRoundtrip)
    {
        json_test_impl impl;
        json::v1::map m;
        m.emplace("key", json::v1::object("value"));
        json::v1::object in(m);
        json::v1::object out;
        ASSERT_EQ(0, impl.test_json_serialisation(in, out));
        ASSERT_EQ(in, out);
    }

    TEST(JsonDatabase, SimpleDatabaseTest)
    {
        json_test_impl impl;
        ASSERT_EQ(0, impl.simple_database_test("test_app"));
    }

} // namespace json_test
