#include "global.h"
/**
 * @brief 
 * SYNTAX: UPDATE table_name WHERE column_name1 bin_op [column_name2 | int_literal]  SET col_name3 = value
 *            0         1     2         3          4                  5               6    7       8    9
 */            
bool syntacticParseUPDATE()
{
    logger.log("syntacticParseUPDATE");
    if (tokenizedQuery.size() != 10 || tokenizedQuery[0] != "UPDATE" || tokenizedQuery[2] != "WHERE" || tokenizedQuery[6] != "SET" || tokenizedQuery[8] != "=")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = UPDATE;
    parsedQuery.updateRelationName = tokenizedQuery[1];
    parsedQuery.updateFirstColumnName = tokenizedQuery[3];
    parsedQuery.updateLastColumnName = tokenizedQuery[7];

    string binaryOperator = tokenizedQuery[4];
    if (binaryOperator == "<")
        parsedQuery.updateBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.updateBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.updateBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.updateBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.updateBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.updateBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[5];
    if (regex_match(secondArgument, numeric))
    {
        parsedQuery.updateType = INT_LITERAL;
        parsedQuery.updateIntLiteral = stoi(secondArgument);
    }
    else
    {
        parsedQuery.selectType = COLUMN;
        parsedQuery.updateSecondColumnName = secondArgument;
    }
    return true;
}

bool semanticParseUPDATE()
{
    logger.log("semanticParseUPDATE");

    if (!tableCatalogue.isTable(parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.updateFirstColumnName, parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.updateLastColumnName, parsedQuery.updateRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    if (parsedQuery.selectType == COLUMN)
    {
        if (!tableCatalogue.isColumnFromTable(parsedQuery.updateSecondColumnName, parsedQuery.updateRelationName))
        {
            cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
            return false;
        }
    }
    return true;
}

void executeUPDATE()
{
    logger.log("executeUPDATE");
    cout << "Executing UPDATE" << endl;
    return;
}