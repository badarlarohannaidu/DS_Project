#include"global.h"
/**
 * @brief File contains method to process GROUP BY commands.
 * 
 * syntax:
 * R <- GROUP BY attribute1 FROM table HAVING 〈Aggregate_Func1(attribute2)〉 bin_op attribute_value RETURN Aggregate_Func2(attribute3)
 * 0  1  2    3    4         5    6      7         8             9           10      11             12          13         14
 * binary operators allowed are: ==, <, <=, >, >=.
 * aggregate functions can be: MAX, MIN, COUNT, SUM, AVG.
 */
bool syntacticParseGROUP(){
    logger.log("syntacticParseGROUP");
    if(tokenizedQuery.size()!= 15 || tokenizedQuery[3] != "BY" || tokenizedQuery[5] != "FROM" || tokenizedQuery[7] != "HAVING" || tokenizedQuery[12] != "RETURN"){
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    parsedQuery.queryType = GROUP;
    parsedQuery.groupResultRelationName = tokenizedQuery[0];
    parsedQuery.groupRelationName = tokenizedQuery[6];
    parsedQuery.groupColumn1Name = tokenizedQuery[4];
    parsedQuery.groupColumn2Name = tokenizedQuery[9];
    parsedQuery.groupColumn3Name = tokenizedQuery[14];


    string aggregateFunction1 = tokenizedQuery[8];
    
    if(aggregateFunction1 == "MAX")
        parsedQuery.groupAggregateType1 = MAX;
    else if(aggregateFunction1 == "MIN")
        parsedQuery.groupAggregateType1 = MIN;
    else if(aggregateFunction1 == "COUNT")
        parsedQuery.groupAggregateType1 = COUNT;
    else if(aggregateFunction1 == "SUM")
        parsedQuery.groupAggregateType1 = SUM;
    else if(aggregateFunction1 == "AVG")
        parsedQuery.groupAggregateType1 = AVG;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    
    string aggregateFunction2 = tokenizedQuery[13];

    if(aggregateFunction2 == "MAX")
        parsedQuery.groupAggregateType2 = MAX;
    else if(aggregateFunction2 == "MIN")
    parsedQuery.groupAggregateType2 = MIN;
    else if(aggregateFunction2 == "COUNT")
    parsedQuery.groupAggregateType2 = COUNT;
    else if(aggregateFunction2 == "SUM")
    parsedQuery.groupAggregateType2 = SUM;
    else if(aggregateFunction2 == "AVG")
    parsedQuery.groupAggregateType2 = AVG;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }

    string binaryOperator = tokenizedQuery[10];

    if(binaryOperator == "==")
        parsedQuery.groupBinaryOperator = EQUAL;
    else if(binaryOperator == "<")
        parsedQuery.groupBinaryOperator = LESS_THAN;
    else if(binaryOperator == "<=")
        parsedQuery.groupBinaryOperator = LEQ;
    else if(binaryOperator == ">")
        parsedQuery.groupBinaryOperator = GREATER_THAN;
    else if(binaryOperator == ">=")
        parsedQuery.groupBinaryOperator = GEQ;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }

}

bool semanticParseGROUP(){
    logger.log("semanticParseGROUP");

    if(tableCatalogue.isTable(parsedQuery.groupResultRelationName)){
        cout<<"SEMANTIC ERROR: Resultant relation already exists"<<endl;
        return false;
    }

    if(!tableCatalogue.isTable(parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Relation doesn't exist"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn1Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn2Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn3Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    return true;
}

void executeGROUP(){
    logger.log("executeGROUP");
    printf("Group by executed\n");
    return;
}