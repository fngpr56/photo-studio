# photo-studio
Fundamentals of programming course project of Yaroslav Yekasov and Luca Gluhhov.

## Source layout

- `main.c`: menu and application loop.
- `input.c` / `input.h`: line, integer, and price input validation.
- `orders.c` / `orders.h`: order data model, dynamic array management, creation, pricing, completion, payment, listing, search, and summaries.
- `storage.c` / `storage.h`: validated CSV loading and temporary-file-based saving.

## Build and run

From the project directory, using GNU Make and GCC or Clang with C11 support or newer:

```sh
make          # Build executions/photo-studio
make run      # Build if needed, then run the application
make clean    # Remove this application's executable, object files, and dependency files
```

Build outputs are stored in the ignored `executions/` directory. Header dependencies are tracked automatically, so editing a header rebuilds the affected source files on the next `make`.

Compiler settings can be overridden on the command line:

```sh
make clean
make CC=clang CFLAGS="-std=c11 -Wall -Wextra -pedantic -g"
```

Run `make clean` before rebuilding with different compiler settings, since Make does not track flag changes.

Alternatively, compile manually:

```sh
mkdir -p executions
cc -std=c11 -Wall -Wextra -pedantic main.c input.c orders.c storage.c -o executions/photo-studio
./executions/photo-studio
```

Compile all four `.c` files together; compiling only `main.c` is not sufficient.

## Orders and persistence

Storage starts with room for two orders and grows by doubling, up to 100 orders. New IDs follow the highest loaded ID rather than the number of records. All allocated memory is released on exit.

The application loads `orders.csv` from the current working directory at startup. A missing file starts an empty studio. Invalid or duplicate rows are reported and skipped; a fatal load error exits without saving. Skipped rows are omitted on the next save.

Menu option **7. Save now** saves immediately. Exiting with option **0** or end-of-input also saves, without adding any partially entered order. Failed exit saves offer retry, exit without saving (a failure exit status), or review orders.

CSV has no header and stores eight comma-separated fields:

```text
id,surname,serviceType,express,basePriceInCents,finalPriceInCents,completed,paid
```

Prices are stored as integer cents. Express orders add 25%, rounded to cents. Paid orders must be completed. Surnames cannot be blank, contain commas or line breaks, or exceed 49 characters.

Saving creates `orders.csv.tmp` exclusively and replaces `orders.csv` only after successful writing and closing. A preexisting temporary file blocks saving and is left untouched; inspect it before removing or moving it. This design assumes **one running application** owns the data file and does not guarantee durability after a power failure. Both local data files are ignored by Git.

## Tests

Run the integration tests with Python 3 after building:

```sh
python3 tests/test_studio.py
```
