/*
===============================================================================

	TGConfigMapping.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "TGConfigMapping.h"
#include "TGStream.h"

// The options file's settings: g_kConfigMapping's initialiser and its
// exit-time destructor.
// FUNCTION: STBC 0x0071c690 _$E44
// FUNCTION: STBC 0x0071c6a0 _$E41
// FUNCTION: STBC 0x0071c6b0 _$E43
// FUNCTION: STBC 0x0071c6c0 _$E42

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0071e280 _$E51
// FUNCTION: STBC 0x0071e2a0 _$E50

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0071dce0 _$E32
// FUNCTION: STBC 0x0071dcf0 _$E29
// FUNCTION: STBC 0x0071dd00 _$E31
// FUNCTION: STBC 0x0071dd10 _$E30
// FUNCTION: STBC 0x0071dd20 _$E38
// FUNCTION: STBC 0x0071dd30 _$E35
// FUNCTION: STBC 0x0071dd40 _$E37
// FUNCTION: STBC 0x0071dd50 _$E36

// The map instances this unit's sections and settings make, with their
// hooks: the NiTMap and NiTStringMap of the sections (NiTMap.h,
// NiTStringMap.h hold the definitions).
// FUNCTION: STBC 0x0071df50 ?KeyToHashIndex@?$NiTMap@PBDPAVTGConfigSection@@@@MBEIPBD@Z
// FUNCTION: STBC 0x0071df60 ?IsKeysEqual@?$NiTMap@PBDPAVTGConfigSection@@@@MBE_NPBD0@Z
// FUNCTION: STBC 0x0071df80 ?SetValue@?$NiTMap@PBDPAVTGConfigSection@@@@MAEXPAV?$NiTMapItem@PBDPAVTGConfigSection@@@@PBDPAVTGConfigSection@@@Z
// FUNCTION: STBC 0x0071dfa0 ?ClearValue@?$NiTMap@PBDPAVTGConfigSection@@@@MAEXPAV?$NiTMapItem@PBDPAVTGConfigSection@@@@@Z
// FUNCTION: STBC 0x0071dfb0 ??1?$NiTStringMap@PAVTGConfigSection@@@@UAE@XZ
// FUNCTION: STBC 0x0071e050 ?KeyToHashIndex@?$NiTStringMap@PAVTGConfigSection@@@@MBEIPBD@Z
// FUNCTION: STBC 0x0071e080 ?IsKeysEqual@?$NiTStringMap@PAVTGConfigSection@@@@MBE_NPBD0@Z
// FUNCTION: STBC 0x0071e0e0 ?SetValue@?$NiTStringMap@PAVTGConfigSection@@@@MAEXPAV?$NiTMapItem@PBDPAVTGConfigSection@@@@PBDPAVTGConfigSection@@@Z
// FUNCTION: STBC 0x0071e130 ?ClearValue@?$NiTStringMap@PAVTGConfigSection@@@@MAEXPAV?$NiTMapItem@PBDPAVTGConfigSection@@@@@Z
// FUNCTION: STBC 0x0071e1e0 ??_G?$NiTMap@PBDPAVTGConfigSection@@@@UAEPAXI@Z
// FUNCTION: STBC 0x0071e260 ??_G?$NiTStringMap@PAVTGConfigSection@@@@UAEPAXI@Z

// DATA: STBC 0x0099c860
TGConfigMapping g_kConfigMapping;

/*
================
TGConfigMapping::TGConfigMapping
================
*/
// FUNCTION: STBC 0x0071c6d0
TGConfigMapping::TGConfigMapping( void ) {
}

/*
================
TGConfigMapping::~TGConfigMapping

Frees the strings the string values hold and deletes the sections, which
delete their values.
================
*/
// FUNCTION: STBC 0x0071c720
TGConfigMapping::~TGConfigMapping( void ) {
	NiTMapIterator pos = sections.GetFirstPos();
	while ( pos != NULL ) {
		const char *sectionName;
		TGConfigSection *section;
		sections.GetNext( pos, sectionName, section );
		if ( section != NULL ) {
			NiTMapIterator valuePos = section->values.GetFirstPos();
			while ( valuePos != NULL ) {
				const char *name;
				TGConfigValue *value;
				section->values.GetNext( valuePos, name, value );
				if ( value != NULL && value->type == CONFIG_STRING ) {
					delete value->stringValue;
				}
			}
			delete section;
		}
	}
	sections.RemoveAll();
}

/*
================
TGConfigSection::~TGConfigSection

Deletes the values.
================
*/
// FUNCTION: STBC 0x0071c950
TGConfigSection::~TGConfigSection( void ) {
	NiTMapIterator pos = values.GetFirstPos();
	while ( pos != NULL ) {
		const char *name;
		TGConfigValue *value;
		values.GetNext( pos, name, value );
		delete value;
	}
	values.RemoveAll();
}

/*
================
TGConfigMapping::GetFloatValue

The float setting of the section; 0 when there is none or it is of another
type.
================
*/
// FUNCTION: STBC 0x0071cae0 ?GetFloatValue@TGConfigMapping@@QAEMPAD0@Z
float TGConfigMapping::GetFloatValue( char *section, char *name ) {
	TGConfigSection *found = FindSection( section );
	if ( found == NULL ) {
		return 0.0f;
	}
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		return 0.0f;
	}
	if ( value->type != CONFIG_FLOAT ) {
		return 0.0f;
	}
	return value->floatValue;
}

/*
================
TGConfigMapping::GetIntValue

The integer setting of the section; 0 when there is none or it is of
another type.
================
*/
// FUNCTION: STBC 0x0071cb60 ?GetIntValue@TGConfigMapping@@QAEHPAD0@Z
int TGConfigMapping::GetIntValue( char *section, char *name ) {
	TGConfigSection *found = FindSection( section );
	if ( found == NULL ) {
		return 0;
	}
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		return 0;
	}
	if ( value->type != CONFIG_INT ) {
		return 0;
	}
	return value->intValue;
}

/*
================
TGConfigMapping::GetStringValue

The string setting of the section; NULL when there is none or it is of
another type.
================
*/
// FUNCTION: STBC 0x0071cbd0 ?GetStringValue@TGConfigMapping@@QAEPADPAD0@Z
char *TGConfigMapping::GetStringValue( char *section, char *name ) {
	TGConfigSection *found = FindSection( section );
	if ( found == NULL ) {
		return NULL;
	}
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		return NULL;
	}
	if ( value->type != CONFIG_STRING ) {
		return NULL;
	}
	return value->stringValue;
}

/*
================
TGConfigMapping::GetTGStringValue

The TGString setting of the section; NULL when there is none or it is of
another type.
================
*/
// FUNCTION: STBC 0x0071cc40 ?GetTGStringValue@TGConfigMapping@@QAEPAVTGString@@PAD0@Z
TGString *TGConfigMapping::GetTGStringValue( char *section, char *name ) {
	TGConfigSection *found = FindSection( section );
	if ( found == NULL ) {
		return NULL;
	}
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		return NULL;
	}
	if ( value->type != CONFIG_TGSTRING ) {
		return NULL;
	}
	return &value->tgString;
}

/*
================
TGConfigMapping::SetFloatValue

Sets the float setting of the section, making the section and the setting
when there are none.
================
*/
// FUNCTION: STBC 0x0071ccb0 ?SetFloatValue@TGConfigMapping@@QAEXPAD0M@Z
void TGConfigMapping::SetFloatValue( char *section, char *name, float floatValue ) {
	TGConfigSection *found = FindOrAddSection( section );
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		value = new TGConfigValue;
	}
	value->type = CONFIG_FLOAT;
	value->floatValue = floatValue;
	found->values.SetAt( name, value );
}

/*
================
TGConfigMapping::SetIntValue
================
*/
// FUNCTION: STBC 0x0071cdd0 ?SetIntValue@TGConfigMapping@@QAEXPAD0H@Z
void TGConfigMapping::SetIntValue( char *section, char *name, int intValue ) {
	TGConfigSection *found = FindOrAddSection( section );
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		value = new TGConfigValue;
	}
	value->type = CONFIG_INT;
	value->intValue = intValue;
	found->values.SetAt( name, value );
}

/*
================
TGConfigMapping::SetStringValue

Keeps a copy of the string.
================
*/
// FUNCTION: STBC 0x0071cef0 ?SetStringValue@TGConfigMapping@@QAEXPAD00@Z
void TGConfigMapping::SetStringValue( char *section, char *name, char *stringValue ) {
	TGConfigSection *found = FindOrAddSection( section );
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		value = new TGConfigValue;
	}
	value->type = CONFIG_STRING;
	// BUG: the string a value of this type already holds is not freed.
	value->stringValue = new char[strlen( stringValue ) + 1];
	strcpy( value->stringValue, stringValue );
	found->values.SetAt( name, value );
}

/*
================
TGConfigMapping::SetTGStringValue
================
*/
// FUNCTION: STBC 0x0071d050 ?SetTGStringValue@TGConfigMapping@@QAEXPAD0PAVTGString@@@Z
void TGConfigMapping::SetTGStringValue( char *section, char *name, TGString *tgStringValue ) {
	TGConfigSection *found = FindOrAddSection( section );
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		value = new TGConfigValue;
	}
	value->type = CONFIG_TGSTRING;
	value->tgString = *tgStringValue;
	found->values.SetAt( name, value );
}

/*
================
TGConfigMapping::HasValue
================
*/
// FUNCTION: STBC 0x0071d180 ?HasValue@TGConfigMapping@@QAE_NPAD0@Z
bool TGConfigMapping::HasValue( char *section, char *name ) {
	TGConfigSection *found = FindSection( section );
	if ( found == NULL ) {
		return false;
	}
	TGConfigValue *value;
	if ( !found->values.GetAt( name, value ) ) {
		return false;
	}
	return true;
}

/*
================
TGConfigMapping::LoadConfigFile

Reads a settings file in the format SaveConfigFile writes: "[name]" opens
a section, then each line until the next section is a value, "name|value"
a number (an integer or a float), "name=value" a string and "name-value"
a TGString. Values replace those of the same name. False when the file
can't be opened.
================
*/
// FUNCTION: STBC 0x0071d1e0
bool TGConfigMapping::LoadConfigFile( char *fileName ) {
	TGStream stream;
	stream.Open( fileName, "rt" );
	if ( stream.GetErrorCode() == -1 ) {
		return false;
	}

	char line[256];
	stream.ReadCLine( line, 255, '\n' );
	while ( !stream.Eof() ) {
		// BUG: a line before the first section is never stepped over, so the loop does not end
		char *mark = strchr( line, '[' );
		if ( mark != NULL && mark == line ) {
			mark = strchr( line, ']' );
			if ( mark != NULL ) {
				*mark = '\0';
				TGConfigSection *section = FindOrAddSection( line + 1 );
				*mark = ']';
				long start = stream.GetPos();
				stream.ReadCLine( line, 255, '\n' );
				long length = stream.GetPos() - start;
				line[length] = '\0';
				while ( !stream.Eof() ) {
					char *open = strchr( line, '[' );
					if ( open != NULL && open == line ) {
						break;
					}
					bool number = false;
					bool wide = false;
					mark = strchr( line, '=' );
					if ( mark == NULL ) {
						mark = strchr( line, '|' );
						if ( mark != NULL ) {
							number = true;
						} else {
							mark = strchr( line, '-' );
							if ( mark != NULL ) {
								wide = true;
							}
						}
					}
					if ( mark != NULL ) {
						char *text = CopyTrimmed( mark + 1 );
						TGConfigValue *value = new TGConfigValue;
						if ( IsIntString( text ) && number ) {
							value->type = CONFIG_INT;
							value->intValue = strtol( text, &mark, 10 );
							delete text;
						} else if ( IsFloatString( text ) && number ) {
							value->type = CONFIG_FLOAT;
							value->floatValue = (float)strtod( text, &mark );
							delete text;
						} else if ( wide ) {
							value->type = CONFIG_TGSTRING;
							// BUG: the text is read as wide characters and never freed
							unsigned short *c = (unsigned short *)text;
							while ( *c != 0 ) {
								value->tgString.InsertChar( value->tgString.GetLength(), *c );
								c++;
							}
						} else {
							value->type = CONFIG_STRING;
							value->stringValue = text;
						}
						mark = strchr( line, '=' );
						if ( mark != NULL || ( mark = strchr( line, '|' ) ) != NULL || ( mark = strchr( line, '-' ) ) != NULL ) {
							*mark = '\0';
						}
						section->values.SetAt( line, value );
					}
					start = stream.GetPos();
					stream.ReadCLine( line, 255, '\n' );
					length = stream.GetPos() - start;
					line[length] = '\0';
				}
			} else {
				long start = stream.GetPos();
				stream.ReadCLine( line, 255, '\n' );
				long length = stream.GetPos() - start;
				line[length] = '\0';
			}
		}
	}
	stream.Close();
	return true;
}

/*
================
TGConfigMapping::SaveConfigFile

Writes the settings to a text file, which must be named *.cfg: each section
as "[name]", then a line for each of its values, "name|value" for a number,
"name=value" for a string and "name-" and the characters for a TGString,
then an empty line. False when the name is not a .cfg file or a write fails.
================
*/
// FUNCTION: STBC 0x0071d600 ?SaveConfigFile@TGConfigMapping@@QAE_NPAD@Z
bool TGConfigMapping::SaveConfigFile( char *fileName ) {
	char text[256];

	NiTMapIterator pos = sections.GetFirstPos();
	if ( strlen( fileName ) < 4 || strcmp( &fileName[strlen( fileName ) - 4], ".cfg" ) != 0 ) {
		return false;
	}

	TGStream file;
	file.Open( fileName, "wt" );
	if ( file.GetErrorCode() ) {
		return false;
	}

	while ( pos != NULL ) {
		const char *sectionName;
		TGConfigSection *section;
		sections.GetNext( pos, sectionName, section );
		if ( section == NULL ) {
			continue;
		}
		char *header = new char[strlen( sectionName ) + 4];
		sprintf( header, "[%s]\n", sectionName );
		file.Write( header, strlen( header ) );
		delete header;

		NiTMapIterator valuePos = section->values.GetFirstPos();
		while ( valuePos != NULL ) {
			const char *name;
			TGConfigValue *value;
			section->values.GetNext( valuePos, name, value );
			if ( value == NULL ) {
				continue;
			}
			switch ( value->type ) {
				case CONFIG_FLOAT:
					sprintf( text, "%s|%f\n", name, value->floatValue );
					file.Write( text, strlen( text ) );
					if ( file.GetErrorCode() ) {
						return false;
					}
					break;
				case CONFIG_INT:
					sprintf( text, "%s|%d\n", name, value->intValue );
					file.Write( text, strlen( text ) );
					if ( file.GetErrorCode() ) {
						return false;
					}
					break;
				case CONFIG_STRING:
					sprintf( text, "%s=%s\n", name, value->stringValue );
					file.Write( text, strlen( text ) );
					if ( file.GetErrorCode() ) {
						return false;
					}
					break;
				case CONFIG_TGSTRING:
					sprintf( text, "%s-", name );
					file.Write( text, strlen( text ) );
					if ( file.GetErrorCode() ) {
						return false;
					}
					int length = value->tgString.GetLength();
					if ( length > 0 ) {
						for ( int i = 0; i < length; i++ ) {
							file.WriteWChar( value->tgString.GetChar( i ) );
							if ( file.GetErrorCode() ) {
								return false;
							}
						}
					} else {
						file.WriteWChar( 0 );
						if ( file.GetErrorCode() ) {
							return false;
						}
					}
					file.WriteChar( '\n' );
					break;
			}
		}
		file.Write( "\n", 1 );
		if ( file.GetErrorCode() ) {
			return false;
		}
	}
	file.Close();
	if ( file.GetErrorCode() ) {
		return false;
	}
	return true;
}

/*
================
TGConfigMapping::FindOrAddSection
================
*/
// FUNCTION: STBC 0x0071da20 ?FindOrAddSection@TGConfigMapping@@QAEPAVTGConfigSection@@PAD@Z
TGConfigSection *TGConfigMapping::FindOrAddSection( char *section ) {
	TGConfigSection *found;
	if ( !sections.GetAt( section, found ) ) {
		found = new TGConfigSection;
		sections.SetAt( section, found );
	}
	return found;
}

/*
================
TGConfigMapping::FindSection
================
*/
// FUNCTION: STBC 0x0071db60 ?FindSection@TGConfigMapping@@QAEPAVTGConfigSection@@PAD@Z
TGConfigSection *TGConfigMapping::FindSection( char *section ) {
	TGConfigSection *found;
	if ( sections.GetAt( section, found ) ) {
		return found;
	}
	return NULL;
}

/*
================
TGConfigMapping::CopyTrimmed

A copy of the text up to its double NUL, with line breaks turned into
spaces and the spaces at both ends left out, itself ending in a double NUL;
NULL for no text (invented name). The text is left as it was but for its
line breaks.
================
*/
// FUNCTION: STBC 0x0071dba0
char *TGConfigMapping::CopyTrimmed( char *text ) {
	// MATCH-PENDING: R17, the end is set beside the start, before the leading blanks are skipped: only the registers show that place
	if ( text == NULL ) {
		return NULL;
	}

	unsigned int length = 0;
	while ( text[length] != '\0' || text[length + 1] != '\0' ) {
		length++;
	}
	for ( unsigned int i = 0; i < length; i++ ) {
		if ( text[i] == '\n' ) {
			text[i] = ' ';
		}
	}

	unsigned int start = 0;
	unsigned int end = length;
	while ( start < length && text[start] == ' ' ) {
		start++;
	}
	do {
		end--;
	} while ( text[end] == ' ' );
	end++;

	char *copy = new char[end - start + 2];
	text[end] = '\0';
	text[end + 1] = '\0';
	memcpy( copy, text + start, end - start + 2 );
	if ( end != length ) {
		text[end] = ' ';
	}
	return copy;
}

/*
================
TGConfigMapping::IsIntString

True when every character is a digit or a minus sign (invented name).
================
*/
// FUNCTION: STBC 0x0071dc40
bool TGConfigMapping::IsIntString( char *text ) {
	if ( text == NULL ) {
		return false;
	}
	for ( unsigned int i = 0; i < strlen( text ); i++ ) {
		char c = text[i];
		if ( ( c < '0' || c > '9' ) && c != '-' ) {
			return false;
		}
	}
	return true;
}

/*
================
TGConfigMapping::IsFloatString

True when every character is a digit, a point or a minus sign (invented
name).
================
*/
// FUNCTION: STBC 0x0071dc90
bool TGConfigMapping::IsFloatString( char *text ) {
	if ( text == NULL ) {
		return false;
	}
	for ( unsigned int i = 0; i < strlen( text ); i++ ) {
		char c = text[i];
		if ( ( c < '0' || c > '9' ) && c != '.' && c != '-' ) {
			return false;
		}
	}
	return true;
}
