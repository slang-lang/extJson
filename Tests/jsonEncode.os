#!/usr/bin/env slang

import libJson;

public void Main(int argc, string args) {
	assert( TestCase1() );
	assert( TestCase2() );
	assert( TestCase3() );
	assert( TestCase4() );
}

private bool TestCase1() const {
	print( "TestCase 1: object" );

	try {
		JsonValue value = jsonEncode( "{ \"key\": \"value\" }" );
		print( value.toString() );

		assert( value.isObject() );

		return value.toString() == "{ \"key\": \"value\" }";
	}
	catch ( string e ) {
		print( "Exception: " + e );
	}

	return false;
}

private bool TestCase2() const {
	print( "TestCase 2: nested values" );

	try {
		string json = "{ \"array\": [ 1, \"two\", [  ], { \"three\": 3 } ], \"false\": false, \"float\": 1.5, \"int\": -17, \"large\": 5000000000, \"null\": null, \"object\": { \"inner\": { \"key\": \"value\" } }, \"true\": true }";

		JsonValue value = jsonEncode( json );
		print( value.toString() );

		var obj = JsonObject value;
		assert( obj.size() == 8 );
		assert( obj.isMember( "array" ) );
		assert( obj[ "int" ].asInt() == -17 );
		assert( obj[ "null" ].isNull() );

		return value.toString() == json;
	}
	catch ( string e ) {
		print( "Exception: " + e );
	}

	return false;
}

private bool TestCase3() const {
	print( "TestCase 3: array and simple values" );

	try {
		assert( jsonEncode( "[ 1, 2 ]" ).toString() == "[ 1, 2 ]" );
		assert( jsonEncode( "[ 1, 2 ]" ).isArray() );
		assert( jsonEncode( "\"text\"" ).toString() == "\"text\"" );
		assert( jsonEncode( "{}" ).toString() == "{  }" );

		return true;
	}
	catch ( string e ) {
		print( "Exception: " + e );
	}

	return false;
}

private bool TestCase4() const {
	print( "TestCase 4: invalid JSON" );

	try {
		jsonEncode( "{ \"key\": " );
	}
	catch ( string e ) {
		print( "Exception: " + e );

		return true;
	}

	return false;
}
