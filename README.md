# webserv*This project has been created as part of the 42 curriculum by <login1>[, <login2>[, <login3>[...]]].*

# webserv

## Description
This repository is the current starting point of the 42 `webserv` project.

At this stage, the project is **not yet an HTTP server**. It is a **clean bootstrap** of the project with:
- a working `Makefile`
- a `main` entry point
- a `WebServer` class
- a first `Config` class
- a minimal configuration file loader
- a very small line-based parser able to read only:
  - `server { ... }`
  - `listen ...;`
  - `root ...;`

The current goal of this codebase is to establish a simple and understandable foundation before implementing:
- a proper config model
- a proper config parser
- listening sockets
- the event loop
- HTTP request parsing
- response generation
- static files
- uploads
- DELETE
- CGI

## Current state

### What is already done
- Project tree created:
  - `include/`
  - `src/`
  - `conf/`
- `Makefile` created and working with:
  - `all`
  - `clean`
  - `fclean`
  - `re`
- Compilation flags set correctly for the project:
  - `-Wall -Wextra -Werror -std=c++98`
- `main.cpp` handles:
  - default config path: `conf/default.conf`
  - optional config path argument
  - usage error if too many arguments are passed
  - exception handling
- `WebServer` class created
- `Config` class created
- Configuration file loading implemented
- Minimal parser implemented for:
  - `server { ... }`
  - `listen ...;`
  - `root ...;`
- Parsed server values are printed when the program runs

### Verified behavior right now
Running the current binary with the current `conf/default.conf` prints:

```text
Starting webserv...
Using configuration file: conf/default.conf
Loaded 1 server block(s).
Server 1:
  host = 0.0.0.0
  port = 8080
  root = www
```

## Important warning about the current parser
The current parser is **only a temporary educational parser**.
It is useful to understand the first parsing steps, but it is **not a final parser** and should not be extended too far in its current form.

### Current limitations
- It parses line by line instead of using proper tokenization.
- It supports only `server`, `listen`, and `root`.
- `ServerConfig` stores only one `host` and one `port`.
- Multiple `listen` directives are not really supported: the last one overwrites the previous one.
- `listen 127.0.0.1;` is incorrectly accepted and interpreted through `atoi`, which is semantically wrong.
- `startsWith("listen")` is too permissive.
- `atoi` is too permissive for strict validation.
- No `location` parsing yet.
- No validation strategy for inheritance / overrides yet.

### Example of the current parsing issue
Current config:

```nginx
server {
    listen 127.0.0.1;
    listen 8080;
    root www;
}
```

This currently ends up as:
- `host = 0.0.0.0`
- `port = 8080`
- `root = www`

That is **not the correct long-term behavior**.
A proper parser should reject `listen 127.0.0.1;` because it is not a valid `port` or `host:port` form.

## Files overview

### `Makefile`
Builds the project in C++98.

### `src/main.cpp`
Program entry point.
- selects config path
- creates `WebServer`
- runs it
- catches exceptions

### `include/WebServer.hpp` / `src/WebServer.cpp`
Current bootstrap server class.
For now it only:
- loads the config
- prints parsed values

### `include/Config.hpp` / `src/Config.cpp`
Current minimal config system.
Contains:
- `ServerConfig`
- config file path storage
- helper functions:
  - `trim`
  - `startsWith`
  - `parseListen`
  - `parseRoot`
- `load()` function reading the config file

### `conf/default.conf`
Temporary test configuration file.

## What remains to do

### Priority 1 — Rebuild the config model properly
Before opening sockets, the config representation should be redesigned.

Recommended next model:
- `ListenConfig`
  - `host`
  - `port`
- `LocationConfig`
  - `path`
  - allowed methods
  - `root`
  - `index`
  - `autoindex`
  - upload settings
  - redirection
  - CGI mapping
- `ServerConfig`
  - multiple `listen`
  - `root`
  - `error_page`
  - `client_max_body_size`
  - `locations`
- `Config`
  - list of servers

### Priority 2 — Replace the current parser
The next real parser should:
- tokenize the file
- parse blocks cleanly
- support multiple `listen`
- reject invalid forms strictly
- parse `location`
- remain easy to explain during evaluation

Suggested order:
1. tokenizer
2. parse `server`
3. parse `listen`, `root`
4. parse `error_page`, `client_max_body_size`
5. parse `location`
6. parse location directives

### Priority 3 — Networking bootstrap
Only after the config model is clean:
- create listening sockets
- `setsockopt`
- `bind`
- `listen`
- non-blocking mode
- store all listening FDs

### Priority 4 — Event-driven server core
- one multiplexing mechanism (`poll`, `select`, `epoll`, or `kqueue`)
- accept clients
- non-blocking reads/writes
- connection state tracking
- request timeout strategy

### Priority 5 — HTTP layer
- request line parsing
- headers parsing
- body parsing
- GET
- POST
- DELETE
- correct status codes
- default error pages

### Priority 6 — Files and routes
- static file serving
- route matching
- index handling
- autoindex
- uploads
- DELETE behavior

### Priority 7 — CGI
- CGI selection by extension
- environment setup
- pipes
- fork/execve
- CGI stdin/stdout handling
- integration into HTTP response generation

### Priority 8 — Evaluation preparation
- clean config examples
- test files
- stress tests
- browser tests
- curl / telnet tests
- README finalization

## Recommended next step after the break
Do **not** continue extending the current line-based parser.

The best next step is:
1. redesign the config data model
2. implement a tokenizer
3. rewrite the parser on top of tokens

That will save time later and avoid rewriting the socket layer twice.

## Notes for future me
When coming back, remember:
- the current parser is a bootstrap, not the final design
- the next task is **not** sockets first
- the next task is **config model + tokenizer + clean parser**
- avoid adding many directives to the current parser
- multiple `listen` support requires a dedicated `ListenConfig`
- `atoi` must be replaced by stricter integer validation
- the current config file is deliberately wrong for a final parser because `listen 127.0.0.1;` should be rejected

## Notes for ChatGPT
When resuming work on this repository:
- first inspect the current code before proposing changes
- preserve C++98 compatibility
- keep explanations pedagogical and explicit
- do not jump directly to advanced networking before the config model is fixed
- do not keep patching the current parser indefinitely
- the preferred direction is:
  - proper config structs
  - tokenizer
  - recursive / structured parser
  - then sockets
- keep the implementation easy to explain during a 42 evaluation

## Build and run

```bash
make
./webserv
```

Or with a custom config:

```bash
./webserv path/to/config.conf
```
