# photo-studio
Fundamentals of programming course project of Yaroslav Yekasov and Luca Gluhhov.

## Source layout

- `main.c`: menu and application loop.
- `input.c` / `input.h`: line, integer, and price input validation.
- `orders.c` / `orders.h`: order data model, creation, pricing, completion, payment, listing, search, and summaries. Pricing and lookup helpers are private to `orders.c`.

## Build and run

From the project directory, using GNU Make and GCC or Clang with C99 support or newer:

```sh
make          # Build executions/photo-studio
make run      # Build if needed, then run the application
make clean    # Remove this application's executable, object files, and dependency files
```

Build outputs are stored in the ignored `executions/` directory. Header dependencies are tracked automatically, so editing a header rebuilds the affected source files on the next `make`.

Compiler settings can be overridden on the command line:

```sh
make clean
make CC=clang CFLAGS="-std=c99 -Wall -Wextra -pedantic -g"
```

Run `make clean` before rebuilding with different compiler settings, since Make does not track flag changes.

Alternatively, compile manually:

```sh
mkdir -p executions
cc -std=c99 -Wall -Wextra -pedantic main.c input.c orders.c -o executions/photo-studio
./executions/photo-studio
```

Compile all three `.c` files together; compiling only `main.c` is no longer sufficient.
