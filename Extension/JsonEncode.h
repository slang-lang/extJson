
#ifndef Slang_Extensions_System_JsonEncode_h
#define Slang_Extensions_System_JsonEncode_h


// Library includes
#include <json/reader.h>
#include <json/value.h>

// Project includes
#include <Core/Designtime/BuildInTypes/StringType.h>
#include <Core/Extensions/ExtensionMethod.h>
#include <Core/Runtime/BuildInTypes/BoolType.h>
#include <Core/Runtime/BuildInTypes/DoubleType.h>
#include <Core/Runtime/BuildInTypes/Int32Type.h>
#include <Core/Runtime/BuildInTypes/StringType.h>
#include <Core/Runtime/BuildInTypes/VoidType.h>
#include <Core/Runtime/Exceptions.h>
#include <Core/VirtualMachine/Controller.h>
#include "Defines.h"

// Forward declarations

// Namespace declarations


namespace Json {


class JsonEncode : public Extensions::ExtensionMethod
{
public:
    JsonEncode()
	: ExtensionMethod(0, "jsonEncode", "JsonValue")
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("source", Designtime::StringType::TYPENAME));

		setSignature(params);
	}

public:
	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* result )
	{
		ParameterList list = mergeParameters(params);

        ParameterList::const_iterator it = list.begin();

        auto param_string = (*it++).value().toStdString();

        Json::Value root;
        Json::Reader reader;
        if ( !reader.parse( param_string, root ) ) {
            throw Runtime::Exceptions::RuntimeException( "invalid JSON: " + reader.getFormattedErrorMessages() );
        }

        encode( root, result );

		return Runtime::ControlFlow::Normal;
	}

private:
    // The libJson objects set up their type and their members inside of their constructors,
    // so we have to construct them just like a script would do it.
    static void construct( const std::string& type, const ParameterList& params, Runtime::Object* result ) {
        *result = *Controller::Instance().repository()->createReference( type, ANONYMOUS_OBJECT, PrototypeConstraints(), Repository::InitilizationType::Final );

        check( result->Constructor( params ) );
    }

    static void addMember( Runtime::Object* parent, ParameterList params, const Json::Value& value ) {
        Runtime::Object member;
        encode( value, &member );

        params.push_back( Parameter::CreateRuntime( "JsonValue", member.getValue(), member.getReference() ) );

        Runtime::VoidType tmp;
        check( parent->execute( &tmp, "addMember", params ) );
    }

    // promotes exceptions which have been thrown inside of a script method
    static void check( Runtime::ControlFlow::E controlflow ) {
        if ( controlflow != Runtime::ControlFlow::Normal ) {
            throw controlflow;
        }
    }

    static void encode( const Json::Value& value, Runtime::Object* result ) {
        ParameterList params;

        switch ( value.type() ) {
            case Json::arrayValue:
                construct( "JsonArray", params, result );

                for ( const auto& element : value ) {
                    addMember( result, ParameterList(), element );
                }
                return;
            case Json::objectValue:
                construct( "JsonObject", params, result );

                for ( const auto& name : value.getMemberNames() ) {
                    addMember( result, { Parameter::CreateRuntime( Runtime::StringType::TYPENAME, name ) }, value[ name ] );
                }
                return;
            case Json::nullValue:
                break;
            case Json::booleanValue:
                params.push_back( Parameter::CreateRuntime( Runtime::BoolType::TYPENAME, value.asBool() ) );
                break;
            case Json::intValue:
            case Json::uintValue:
                if ( value.isInt64() ) {
                    params.push_back( Parameter::CreateRuntime( Runtime::Int32Type::TYPENAME, static_cast<int64_t>( value.asInt64() ) ) );
                    break;
                }
                // too large for an integer
                // fall through
            case Json::realValue:
                params.push_back( Parameter::CreateRuntime( Runtime::DoubleType::TYPENAME, value.asDouble() ) );
                break;
            case Json::stringValue:
                params.push_back( Parameter::CreateRuntime( Runtime::StringType::TYPENAME, value.asString() ) );
                break;
        }

        construct( "JsonValue", params, result );
    }
};


}


#endif
