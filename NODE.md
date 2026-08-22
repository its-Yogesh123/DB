# Node 
- JS is language but created for small task lik UI update so single threaded only for browser
- Then we want it like other language for server but it cann't interact with OS/system
- Node come with environment where we can access js as fully flegde language having acces s to netwrokifn + OS
- It basically embedd V8 (js interpreter for logic) with C++ (for I/O)


# Why Node ?
- Single Threaded - No memory / other overhead => fater and memory efficient
- Non Blocking I/O
    - As js is single threaded so for a request that dwmans I/O we cann't block that thread so we pass
    that job to C++ thread pool they handle it also js tag a callback with that such that after completion of
    job tahe callback pushed into queue whenever main thread see it in event loop an free for execution
- Due to this is handle multiple Concurrent request effciently

- Event-Driven & The Event Loop



- NODE is not for CPU intensive tasks => because all logic is done by js liek expensive math etc only some 
    in builata task like file handli (fs) adn http (networkign) liek these c++ handles

- process : global object have ing=formation about current process