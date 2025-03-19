#include"global.h"
/**
 * @brief File contains method to process ORDER BY commands.
 * 
 * syntax:
 * R <- ORDER BY attribute_name ASC|DESC ON table_name
 * 
 * sorting_order = ASC | DESC 
 */
bool syntacticParseORDER(){
    logger.log("syntacticParseORDER");
    if(tokenizedQuery.size()!= 8 || tokenizedQuery[3] != "BY" || tokenizedQuery[6] != "ON"){
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    parsedQuery.queryType = ORDER;
    parsedQuery.orderResultRelationName = tokenizedQuery[0];
    parsedQuery.orderRelationName = tokenizedQuery[7];
    parsedQuery.orderColumnName = tokenizedQuery[4];
    string sortingStrategy = tokenizedQuery[5];
    if(sortingStrategy == "ASC")
        parsedQuery.sortingStrategy = ASC;
    else if(sortingStrategy == "DESC")
        parsedQuery.sortingStrategy = DESC;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    return true;
}

bool semanticParseORDER(){
    logger.log("semanticParseORDER");

    if(tableCatalogue.isTable(parsedQuery.orderResultRelationName)){
        cout<<"SEMANTIC ERROR: Resultant relation already exists"<<endl;
        return false;
    }

    if(!tableCatalogue.isTable(parsedQuery.orderRelationName)){
        cout<<"SEMANTIC ERROR: Relation doesn't exist"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.orderColumnName, parsedQuery.orderRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    return true;
}

void executeORDER(){
    logger.log("executeORDER");
    printf("Order by executed\n");
    return;
}