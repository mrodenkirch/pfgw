#ifndef F_ALTERNATINGFACTORIAL_H
#define F_ALTERNATINGFACTORIAL_H

#include "pffunctionsymbol.h"

class F_AlternatingFactorial : public PFFunctionSymbol
{
public:
	F_AlternatingFactorial();

	DWORD MinimumArguments() const;
	DWORD MaximumArguments() const;
	DWORD GetArgumentType(DWORD dwIndex) const;
	PFString GetArgumentName(DWORD dwIndex) const;
	PFBoolean CallFunction(PFSymbolTable* pContext);
};

#endif 
