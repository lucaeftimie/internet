#include <stdio.h>
#include "./api/duckdb.h"
int main(){

    duckdb_database in_db;
    const char* path = "/home/luca/internet/database_files/internet_use_database.duckdb";
    if(duckdb_open(path, &in_db) == DuckDBError){
        printf("The database cannot be opened.\n");
    }


    duckdb_connection out_conn;
    if (duckdb_connect(in_db, &out_conn) == DuckDBError){
        printf("The connection cannot be established.\n");
    }


    duckdb_state state;
    duckdb_result result;

    state = duckdb_query(out_conn, "SELECT time_period, geopolitical_entity, obs_value from internet_use LIMIT 10;", &result);

    if (state == DuckDBError){
        printf("The query failed.\n");
    }else{

        idx_t row_count = duckdb_row_count(&result);
        idx_t column_count = duckdb_column_count(&result);

        // 15 characters - time period
        printf("-------------------------------------------\n");
        printf("| Time period  | Country\t\t| Value\t\n");
        printf("-------------------------------------------\n");

        for(idx_t row = 0; row < row_count; row++){
            printf("| ");
            for(idx_t col = 0; col < column_count; col++){
                auto str_val = duckdb_value_varchar(&result, col, row);
                printf("%s", str_val);
                if (col == 0) printf("\t\t   ");


                duckdb_free(str_val);
            }
            printf("\n-------------------------------------------\n");

        }

    }


    
    duckdb_disconnect(&out_conn);
    duckdb_close(&in_db);
        

    return 0;
}
