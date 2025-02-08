#include "global.h"

/**
 * @brief 
 * SYNTAX: ROTATE <relation_name> 
 */

bool syntacticParseROTATE()
{ tabormat=1;
    logger.log("syntacticParseROTATE");

    if ( tokenizedQuery.size() != 2)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }

    parsedQuery.queryType = ROTATE;
    parsedQuery.exportRelationName = tokenizedQuery[1];
    return true;
}

bool semanticParseROTATE()
{
    logger.log("semanticParseROTATE");
    //Table should exist
    if (matrixCatalogue.isMatrix(parsedQuery.exportRelationName))
        return true;
    cout << "SEMANTIC ERROR: No such relation exists" << endl;
    return false;
}

void executeROTATE()
{   
if(tabormat==1){
    Matrix* table = matrixCatalogue.getMatrix(parsedQuery.exportRelationName);
   // table->rotate();
    logger.log("executeROTATE");
    return;
}

}
