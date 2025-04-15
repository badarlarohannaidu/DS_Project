#include "global.h"
/**
 * @brief 
 * SYNTAX: DELETE FROM table_name WHERE column_name1 bin_op [column_name2 | int_literal]
 *            0     1     2         3          4        5               6 
 */            
bool syntacticParseDELETE()
{
    logger.log("syntacticParseDELETE");
    if (tokenizedQuery.size() != 7 || tokenizedQuery[0] != "DELETE" || tokenizedQuery[1] != "FROM" || tokenizedQuery[3] != "WHERE")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = DELETE;
    parsedQuery.deleteRelationName = tokenizedQuery[2];
    parsedQuery.deleteFirstColumnName = tokenizedQuery[4];

    string binaryOperator = tokenizedQuery[5];
    if (binaryOperator == "<")
        parsedQuery.deleteBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.deleteBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.deleteBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.deleteBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.deleteBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.deleteBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[6];
    if (regex_match(secondArgument, numeric))
    {
        parsedQuery.deleteType = INT_LITERAL;
        parsedQuery.deleteIntLiteral = stoi(secondArgument);
    }
    else
    {
        parsedQuery.selectType = COLUMN;
        parsedQuery.deleteSecondColumnName = secondArgument;
    }
    return true;
}

bool semanticParseDELETE()
{
    logger.log("semanticParseDELETE");

    if (!tableCatalogue.isTable(parsedQuery.deleteRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.deleteFirstColumnName, parsedQuery.deleteRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    if (parsedQuery.selectType == COLUMN)
    {
        if (!tableCatalogue.isColumnFromTable(parsedQuery.deleteSecondColumnName, parsedQuery.deleteRelationName))
        {
            cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
            return false;
        }
    }
    return true;
}

void executeDELETE()
{
    logger.log("executeDELETE");
    cout << "Executing DELETE" << endl;
    return;
}