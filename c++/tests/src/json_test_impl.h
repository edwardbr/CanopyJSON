// Copyright (c) 2026 Edward Boggis-Rolfe All rights reserved.

#pragma once

#include <string>

// rpc/rpc.h must come before json/json_dom.h because json_dom.h uses yas internal
// types (type_prop, ser_case, etc.) that are brought in transitively via rpc.h.
#include <rpc/rpc.h>
#include <json/json_dom.h>

namespace json_test
{
    // Direct implementation of the json_test interface methods.
    // These are called in-process from main.cpp without going through an RPC transport.
    // The corresponding IDL (tests/interface/json_test/json_test.idl) defines the contract
    // so that the same methods can be exposed over RPC in future integration tests.
    class json_test_impl
    {
    public:
        int test_json_objects();
        int test_json_serialisation(const json::v1::object& in, json::v1::object& out);
        int simple_database_test(const std::string& app_name);
    };
} // namespace json_test
