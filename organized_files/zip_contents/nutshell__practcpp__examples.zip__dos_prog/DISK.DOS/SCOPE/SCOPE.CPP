int global;                     // a global variable
main()
{
    int   local;                // a local variable

    global = 1;                 // global can be used here
    local = 2;                  // so can local

    {                           // Beginning a new block
        int   very_local;       // this is local to the block

        very_local = global +local;
    }

    // We just closed the block 
    // very_local can not be used 
}
