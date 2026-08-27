#include "pfoopch.h"
#include "f_alternating-factorial.h"
#include "symboltypes.h"
#include "pfintegersymbol.h"

#include "f_trivial.h"
#include "pffactorizationsymbol.h"
#include "factornode.h"

F_AlternatingFactorial::F_AlternatingFactorial()
   : PFFunctionSymbol("AF")
{}

DWORD F_AlternatingFactorial::MinimumArguments() const
{
   return 1;
}

DWORD F_AlternatingFactorial::MaximumArguments() const
{
   return 1;
}

DWORD F_AlternatingFactorial::GetArgumentType(DWORD /*dwIndex*/) const
{
   return INTEGER_SYMBOL_TYPE;
}

PFString F_AlternatingFactorial::GetArgumentName(DWORD dwIndex) const
{
   PFString sRetval = "";
   switch (dwIndex)
   {
   case 0:
      sRetval = "_C";
      break;
   default:
      break;
   }
   return sRetval;
}

PFBoolean F_AlternatingFactorial::CallFunction(PFSymbolTable* pContext)
{
   PFBoolean bRetval = PFBoolean::b_false;

   Integer af;
   Integer factorial;

   // what to do next depends if we are running in one or two parameter mode
   IPFSymbol* pCnt = pContext->LookupSymbol("_C");

   Integer* C = ((PFIntegerSymbol*)pCnt)->GetValue();
   int nMax = ((*C) & INT_MAX);
   int nMin = 1;
   int sign;

   if (nMax & 1)
   {
      factorial = 1;
      sign = -1;
   }
   else
   {
      factorial = -1;
      sign = +1;
   }
   
   af = 1;

   for (nMin=2; nMin<=nMax; nMin++)
   {
      factorial *= nMin;
      af = af + (sign * factorial);

      sign *= -1;
   }

   if (af < 0)
      af *= -1;

   Integer* r = new Integer(af);

   pContext->AddSymbol(new PFIntegerSymbol("_result", r));
   bRetval = PFBoolean::b_true;

   return bRetval;
}
