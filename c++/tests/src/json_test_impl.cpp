// Copyright (c) 2026 Edward Boggis-Rolfe All rights reserved.
//
// Adapted from secretarium/dc_apps/sdk_v3_test_app/lib/src/test_json.cpp
// sdk::v3::to_json        → rpc::to_yas_json<std::string>
// sdk::v3::from_json      → rpc::from_yas_json  (byte_span constructed from std::string)
// sdk::v3::to_binary      → rpc::to_yas_binary
// sdk::v3::from_binary<T> → rpc::from_yas_binary
// error_types::TEST_ERROR → 1
// error_types::OK         → 0

#include "json_test_impl.h"

#include <cstdio>
#include <string>
#include <vector>

#include <rpc/rpc.h>

namespace json_test
{

    // ---------------------------------------------------------------------------
    // helpers that mirror sdk::v3::to_json / from_json / to_binary / from_binary
    // ---------------------------------------------------------------------------

    static std::string to_json(const json::v1::object& obj)
    {
        return rpc::to_yas_json<std::string>(obj);
    }

    // Accepts a std::string so that char literals and raw strings can be passed
    // without explicit casts; byte_span has a const std::string& constructor.
    static std::string from_json(
        const std::string& data,
        json::v1::object& obj)
    {
        return rpc::from_yas_json(data, obj);
    }

    static std::string from_json(
        const std::string& data,
        json::v1::map& obj)
    {
        return rpc::from_yas_json(data, obj);
    }

    static std::vector<uint8_t> to_binary(const json::v1::object& obj)
    {
        return rpc::to_yas_binary(obj);
    }

    template<typename T>
    static std::string from_binary(
        const std::vector<uint8_t>& data,
        T& obj)
    {
        return rpc::from_yas_binary(rpc::byte_span{data}, obj);
    }

    // ---------------------------------------------------------------------------
    // number-parsing helpers (unchanged from test_json.cpp)
    // ---------------------------------------------------------------------------

    static bool expect_bad_number(const char* data)
    {
        json::v1::object obj;
        return !from_json(data, obj).empty();
    }

    static bool expect_good_number(const char* data)
    {
        json::v1::object obj;
        if (!from_json(data, obj).empty())
            return false;
        double val = obj.get<double>();
        double val2 = std::stod(data);
        return val == val2;
    }

    static bool is_working_double(const char* data)
    {
        json::v1::object obj;
        if (!from_json(data, obj).empty())
            return false;
        return obj == json::v1::object(std::stod(data));
    }

    template<typename T> static bool test_undersized_get()
    {
        json::v1::object obj(3.4028234e38);
        try
        {
            obj.convert_to_int<T>();
        }
        catch (const std::exception&)
        {
            return true;
        }
        return false;
    }

    // ---------------------------------------------------------------------------
    // test_json_objects
    // ---------------------------------------------------------------------------

    int json_test_impl::test_json_objects()
    {
        { // do nothing test
            json::v1::object obj(nullptr);
            std::ignore = obj;
        }

        /////////////////////////////////////////
        // saving tests
        /////////////////////////////////////////

        { // const std::string& test
            std::string hello("hello");
            json::v1::object obj(hello);
            auto res = to_json(obj);
            if (res != "\"hello\"")
                return 1;
        }

        { // std::string&& test
            json::v1::object obj(std::string("hello"));
            auto res = to_json(obj);
            if (res != "\"hello\"")
                return 1;
        }

        { // const char* test
            json::v1::object obj("hello");
            auto res = to_json(obj);
            if (res != "\"hello\"")
                return 1;
        }

        { // int64 test
            json::v1::object obj(1L);
            auto res = to_json(obj);
            if (res != "1")
                return 1;
        }

        { // double test
            json::v1::object obj(0.1);
            auto res = to_json(obj);
            if (res != "0.1")
                return 1;
        }

        { // nullptr test
            json::v1::object obj(nullptr);
            auto res = to_json(obj);
            if (res != "null")
                return 1;
        }

        { // true test
            json::v1::object obj(true);
            auto res = to_json(obj);
            if (res != "true")
                return 1;
        }

        { // false test
            json::v1::object obj(false);
            auto res = to_json(obj);
            if (res != "false")
                return 1;
        }

        { // const json_array& test
            json::v1::array arr;
            json::v1::object obj(arr);
            auto res = to_json(obj);
            if (res != "[]")
                return 1;
        }

        { // json_array&& test
            json::v1::object obj((json::v1::array()));
            auto res = to_json(obj);
            if (res != "[]")
                return 1;
        }

        { // single item json_array test
            json::v1::array arr;
            arr.emplace_back(json::v1::object(1L));
            json::v1::object obj(arr);
            auto res = to_json(obj);
            if (res != "[1]")
                return 1;
        }

        { // double item json_array test
            json::v1::array arr;
            arr.emplace_back(json::v1::object(1L));
            arr.emplace_back(json::v1::object(1L));
            json::v1::object obj(arr);
            auto res = to_json(obj);
            if (res != "[1,1]")
                return 1;
        }

        { // const json_struct& test
            json::v1::map str;
            json::v1::object obj(str);
            auto res = to_json(obj);
            if (res != "{}")
                return 1;
        }

        { // json_struct&& test
            json::v1::object obj((json::v1::map()));
            auto res = to_json(obj);
            if (res != "{}")
                return 1;
        }

        { // single item json_struct test
            json::v1::map arr;
            arr.try_emplace(std::string("test1"), json::v1::object(1L));
            json::v1::object obj(arr);
            auto res = to_json(obj);
            if (res != "{\"test1\":1}")
                return 1;
        }

        { // double item json_struct test
            json::v1::map arr;
            arr.emplace("test1", json::v1::object(1L));
            arr.emplace("test2", json::v1::object(1L));
            json::v1::object obj(arr);
            auto res = to_json(obj);
            if (res != "{\"test1\":1,\"test2\":1}" && res != "{\"test2\":1,\"test1\":1}")
                return 1;
        }

        /////////////////////////////////////////
        // loading tests
        /////////////////////////////////////////

        { // const std::string& test
            json::v1::object obj;
            from_json("\"hello\"", obj);

            if (obj != json::v1::object("hello"))
                return 1;
            if (obj.get<std::string>() != std::string("hello"))
                return 1;
        }

        { // int64 test
            json::v1::object obj;
            from_json("1", obj);

            if (obj != json::v1::object(1L))
                return 1;
            if (obj.get<double>() != 1)
                return 1;
        }

        { // double test
            json::v1::object obj;
            from_json("0.1", obj);

            if (obj != json::v1::object(0.1))
                return 1;
            if (obj.get<double>() != 0.1)
                return 1;
        }

        { // nullptr test
            json::v1::object obj;
            from_json("null", obj);

            if (obj != json::v1::object())
                return 1;
            if (obj.get_type() != json::v1::object::type::null_type)
                return 1;
        }

        { // true test
            json::v1::object obj;
            from_json("true", obj);

            if (obj != json::v1::object(true))
                return 1;
            if (!obj.get<bool>())
                return 1;
        }

        { // false test
            json::v1::object obj;
            from_json("false", obj);

            if (obj != json::v1::object(false))
                return 1;
            if (obj.get<bool>())
                return 1;
        }

        { // const json_array& test
            json::v1::object obj;
            from_json("[]", obj);

            if (obj != json::v1::object((json::v1::array())))
                return 1;
            if (obj.get<json::v1::array>() != json::v1::array())
                return 1;
        }

        { // single item json_array test
            json::v1::object obj;
            from_json("[1]", obj);

            json::v1::array arr;
            arr.emplace_back(json::v1::object(1L));
            if (obj != json::v1::object(arr))
                return 1;
        }

        { // double item json_array test
            json::v1::object obj;
            from_json("[1,1]", obj);

            json::v1::array arr;
            arr.emplace_back(json::v1::object(1L));
            arr.emplace_back(json::v1::object(1L));
            if (obj != json::v1::object(arr))
                return 1;
        }

        { // const json_struct& test
            json::v1::object obj;
            from_json("{}", obj);

            json::v1::map str;
            if (obj != json::v1::object(str))
                return 1;
            if (obj.get<json::v1::map>() != json::v1::map())
                return 1;
        }

        { // single item json_struct test
            json::v1::object obj;
            from_json("{\"test1\":1}", obj);

            json::v1::map str;
            str.try_emplace(std::string("test1"), json::v1::object(1L));
            if (obj != json::v1::object(str))
                return 1;
        }

        { // double item json_struct test
            json::v1::object obj;
            from_json("{\"test1\":1,\"test2\":1}", obj);

            json::v1::map str;
            str.try_emplace(std::string("test1"), json::v1::object(1L));
            str.emplace("test2", json::v1::object(1L));
            if (obj != json::v1::object(str))
                return 1;
        }

        {
            json::v1::map map;
            from_json(
                std::string(R"__(
                    {
                        "model_format": "LLAMA2",
                        "system_prompt": "",
                        "temperature": 0.8,
                        "seed": 28374623
                    }
                )__"),
                map);
            if (map.size() != 4)
                return 1;
            if (map["model_format"].get<std::string>() != "LLAMA2")
                return 1;
            if (map["system_prompt"].get<std::string>() != "")
                return 1;
            if (map["temperature"].get<double>() != 0.8)
                return 1;
            if (map["seed"].convert_to_int<int>() != 28374623)
                return 1;
        }

        /////////////////////////////////////////
        // complex nested object test
        /////////////////////////////////////////

        {
            std::string json_text = R"_(
                    {
                        "array": [
                            1,
                            2,
                            3
                        ],
                        "boolean": true,
                        "null": null,
                        "number": 123,
                        "object": {
                            "a": "b",
                            "c": "d",
                            "e": "f"
                        },
                        "string": "Hello World"
                    }
                )_";

            json::v1::object res;
            if (!from_json(json_text, res).empty())
                return 1;
            auto deserialised = to_json(res);
            if (deserialised.empty())
                return 1;

            // unpack the map in the object
            const auto& map = res.get<json::v1::map>();

            {
                auto it = map.find("string");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                const auto& str_val = child.get<std::string>();
                if (str_val != "Hello World")
                    return 1;
            }

            {
                auto it = map.find("array");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                const auto& arr = child.get<json::v1::array>();
                if (arr.size() != 3)
                    return 1;
                if (arr[0] != json::v1::object(1))
                    return 1;
            }

            {
                auto it = map.find("boolean");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                const auto& b = child.get<bool>();
                if (!b)
                    return 1;
            }

            {
                auto it = map.find("null");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                if (child != json::v1::object(nullptr))
                    return 1;
            }

            {
                auto it = map.find("number");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                if (child != json::v1::object(123))
                    return 1;
            }

            {
                auto it = map.find("object");
                if (it == map.end())
                    return 1;
                const auto& child = it->second;
                const auto& inner_map = child.get<json::v1::map>();
                if (inner_map.size() != 3)
                    return 1;
                const json::v1::object& ob = inner_map.at("a");
                if (ob != json::v1::object("b"))
                    return 1;
            }

            // reparse the re-serialised value and compare with the original parsed form
            json::v1::object res2;
            if (!from_json(deserialised, res2).empty())
                return 1;
            if (res != res2)
                return 1;

            std::printf("  json roundtrip: %s\n", deserialised.c_str());
        }

        /////////////////////////////////////////
        // string parsing tests
        /////////////////////////////////////////

        {
            if (!expect_bad_number("A"))
                return 1;
            if (!expect_bad_number("01"))
                return 1;
            if (!expect_bad_number("-01"))
                return 1;
            if (!expect_bad_number(".e"))
                return 1;
            if (!expect_bad_number(".E"))
                return 1;
            if (!expect_bad_number("-.e"))
                return 1;
            if (!expect_bad_number("-.E"))
                return 1;
            if (!expect_bad_number("3e1000"))
                return 1;

            if (!expect_good_number("1"))
                return 1;
            if (!expect_good_number("-1"))
                return 1;
            if (!expect_good_number("9"))
                return 1;
            if (!expect_good_number("-9"))
                return 1;
            if (!expect_good_number("99"))
                return 1;
            if (!expect_good_number("-99"))
                return 1;
            if (!expect_good_number("10"))
                return 1;
            if (!expect_good_number("-10"))
                return 1;
            if (!expect_good_number(".1"))
                return 1;
            if (!expect_good_number("-.1"))
                return 1;
            if (!expect_good_number("0.1"))
                return 1;
            if (!expect_good_number("-0.1"))
                return 1;
            if (!expect_good_number("0.9"))
                return 1;
            if (!expect_good_number("0.99"))
                return 1;

            if (!expect_good_number("0e0"))
                return 1;
            if (!expect_good_number("0e1"))
                return 1;
            if (!expect_good_number("0E0"))
                return 1;
            if (!expect_good_number("0E1"))
                return 1;
            if (!expect_good_number("0E+0"))
                return 1;
            if (!expect_good_number("0E+1"))
                return 1;
            if (!expect_good_number("0E-0"))
                return 1;
            if (!expect_good_number("0E-1"))
                return 1;

            if (!is_working_double("3.4028234e38")) // FLT_MAX
                return 1;
            if (!is_working_double("-3.4028234e38")) // -FLT_MAX
                return 1;
            if (!is_working_double("1.17549435e-38")) // FLT_MIN
                return 1;
            if (!is_working_double("-1.17549435e-38")) // -FLT_MIN
                return 1;
        }

        /////////////////////////////////////////
        // binary serialisation tests
        /////////////////////////////////////////

        { // const std::string& test
            std::string hello("hello");
            json::v1::object obj(hello);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // int64 test
            json::v1::object obj(1L);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // double test
            json::v1::object obj(0.1);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // nullptr test
            json::v1::object obj(nullptr);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // true test
            json::v1::object obj(true);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // false test
            json::v1::object obj(false);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // double item json_array test
            json::v1::array arr;
            arr.emplace_back(json::v1::object(1L));
            arr.emplace_back(json::v1::object(1L));
            json::v1::object obj(arr);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        { // double item json_struct test
            json::v1::map arr;
            arr.emplace("test1", json::v1::object(1L));
            arr.emplace("test2", json::v1::object(1L));
            json::v1::object obj(arr);

            auto res = to_binary(obj);
            json::v1::object target;
            if (!from_binary(res, target).empty())
                return 1;
            if (target != obj)
                return 1;
        }

        /////////////////////////////////////////
        // convert_to_int overflow detection
        /////////////////////////////////////////

        if (!test_undersized_get<int8_t>())
            return 1;
        if (!test_undersized_get<int16_t>())
            return 1;
        if (!test_undersized_get<int32_t>())
            return 1;
        if (!test_undersized_get<int64_t>())
            return 1;
        if (!test_undersized_get<uint8_t>())
            return 1;
        if (!test_undersized_get<uint16_t>())
            return 1;
        if (!test_undersized_get<uint32_t>())
            return 1;
        if (!test_undersized_get<uint64_t>())
            return 1;

        return 0;
    }

    // ---------------------------------------------------------------------------
    // test_json_serialisation — roundtrip via the out parameter (mirrors RPC path)
    // ---------------------------------------------------------------------------

    int json_test_impl::test_json_serialisation(
        const json::v1::object& in,
        json::v1::object& out)
    {
        out = in;
        return 0;
    }

    // ---------------------------------------------------------------------------
    // simple_database_test — stub; no database service in this project
    // ---------------------------------------------------------------------------

    int json_test_impl::simple_database_test(const std::string& app_name)
    {
        // TODO: wire up to a real database service once one is available.
        std::printf("  simple_database_test: app_name=%s (stub — always OK)\n", app_name.c_str());
        return 0;
    }

} // namespace json_test
