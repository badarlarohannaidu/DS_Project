#include "global.h"
/**
 * @brief 
 * SYNTAX: INSERT INTO table_name ( col1 = val1, col2 = val2, col3 = val3 … )
 *            0     1     2         
 */            
bool syntacticParseINSERT()
{
    logger.log("syntacticParseINSERT");

    return true;
}

bool semanticParseINSERT()
{
    logger.log("semanticParseINSERT");

    return true;
}

void executeINSERT()
{
    logger.log("executeINSERT");
    cout << "Executing INSERT" << endl;
    return;
}