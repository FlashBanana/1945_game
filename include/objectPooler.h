/*
def poolFactory(create_function, pool_size = 30):
    pool = []
    for i in range(pool_size):
        element = create_function()
        pool.append(element)
    return pool
*/

// void poolFactory(void* create_function(),int pool_size = 30)
// {
//     int pool[30];
//     void* element = create_function();
//     for(int i = 0; i < pool_size; i++)
//     {
//         element = create_function();
//         pool.append(element);
//     }
// }