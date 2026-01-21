# Flashpack

Production-grade JavaScript module bundler written in C++17 with CMake.

## Features

- **ES6 Module Support**: Handle import/export statements
- **Dependency Resolution**: Resolve local module paths with fallback extensions
- **Circular Dependency Detection**: Prevent infinite loops
- **Minification**: Optional code minification (default: ON)
- **Sourcemaps**: Optional sourcemap generation (default: ON)
- **Module Graph Analysis**: Inspect dependency graph
- **Windows Compatible**: Built and tested on MinGW g++
- **Zero External Dependencies**: No Boost, Node, Python, or other libraries

## Quick Start

```bash
cmake -S . -B build
cmake --build build
build\flashpack.exe bundle --entry example/index.js --out dist/bundle.js
```

## Usage

### Bundle JavaScript

```bash
flashpack bundle --entry src/index.js --out dist/bundle.js
```

### Bundle with Options

```bash
flashpack bundle --entry src/index.js --out dist/bundle.js --no-minify
flashpack bundle --entry src/index.js --out dist/bundle.js --no-sourcemap
flashpack bundle --entry src/index.js --out dist/bundle.js --verbose
```

### View Dependency Graph

```bash
flashpack graph --entry src/index.js
```

### Show Version

```bash
flashpack version
```

## Example

### Input Files

**src/index.js**
```javascript
import { add, multiply } from "./math.js";
import * as utils from "./utils.js";

const result = add(5, 3);
console.log("Result:", result);
```

**src/math.js**
```javascript
export function add(a, b) {
    return a + b;
}

export function multiply(a, b) {
    return a * b;
}
```

**src/utils.js**
```javascript
export function greeting(name) {
    return "Hello, " + name + "!";
}
```

### Bundle Output

```javascript
(function(){
  var modules = {};
  var cache = {};
  
  function require(id) {
    if (cache[id]) return cache[id].exports;
    var m = cache[id] = { exports: {} };
    modules[id](require, m, m.exports);
    return m.exports;
  }
  
  modules[0] = function(require, module, exports) {
    const result = add(5, 3);
    console.log("Result:", result);
  };
  
  modules[1] = function(require, module, exports) {
    function add(a, b) { return a + b; }
    exports.add = add;
  };
  
  modules[2] = function(require, module, exports) {
    function greeting(name) { return "Hello, " + name + "!"; }
    exports.greeting = greeting;
  };
  
  require(0);
})();
```

## Build Requirements

- C++17 compiler
- CMake 3.16+
- Standard library support for:
  - `<string>`, `<vector>`, `<map>`
  - `<filesystem>`
  - `<fstream>`, `<sstream>`
  - `<memory>`, `<optional>`
  - `<stdexcept>`

## Supported Import/Export Syntax

### Imports
```javascript
import x from "./mod.js"              // default import
import { a, b } from "./mod.js"       // named imports
import { a as x } from "./mod.js"     // renamed imports
import * as ns from "./mod.js"        // namespace import
import "./mod.js"                     // side-effect import
```

### Exports
```javascript
export default value                   // default export
export const x = 10                    // named export
export function fn() {}                // function export
export { a, b }                        // re-export
export { a as x }                      // renamed re-export
```

## Limitations

- Local modules only (no npm package resolution)
- Basic minification (not as aggressive as uglify)
- Sourcemap basic mapping (not perfect column precision)
- CommonJS output format only (no ES6 output)

## Error Handling

Clean error messages with context:
```
[ERROR] Cannot resolve module: ./missing.js
[ERROR] Circular dependency detected: module1.js
[ERROR] Cannot read file: /path/to/file.js
```

Exit codes:
- `0` - Success
- `1` - Error during execution

## Performance

- Fast single-pass resolution
- Caches resolved paths
- Efficient string operations
- Minimal memory footprint

## Files

- `CMakeLists.txt` - Build configuration
- `src/main.cpp` - Entry point
- `src/cli/*` - CLI argument parsing and orchestration
- `src/scanner/*` - JavaScript tokenization
- `src/parser/*` - Module statement parsing
- `src/resolver/*` - Path resolution
- `src/module_graph/*` - Dependency graph
- `src/bundler/*` - Bundling, minification, sourcemaps
- `src/logger/*` - Structured logging
- `src/error/*` - Error handling
- `example/*` - Example modules

## License

Built as a production engineering exercise in C++17.
