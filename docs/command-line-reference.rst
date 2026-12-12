Command-Line Reference
======================

All flags are passed directly to the test executable:

.. code-block:: bash

   ./my_tests [flags...]

Run ``./my_tests -h`` to print the built-in help screen (also lists any
plugin-provided flags).

Query Flags (do not run tests)
-------------------------------

.. option:: -h

   Print help screen and exit.

Each flag prints one entry per line, so the output can be parsed by line, for
example by CMake's :cmake:command:`discover_tests <cmake:command:discover_tests>`
(see :doc:`ctest`).

.. option:: -lg

   Print all group names, one per line.

.. option:: -ln

   Print the names of the units that can be run on their own, one per line:
   ``group.name`` for an ordinary test, and ``group`` for an ordered group (see
   :c:macro:`TEST_ORDERED`), whose tests have to run together.

.. option:: -ll

   Print the same units with their locations, as ``<unit> <line> <file>``, one
   per line.  The line and file are those of the test, or, for an ordered group,
   of its :c:macro:`TEST_GROUP`.  Run a unit with :option:`-st`.

.. option:: -lgl

   Print every group with its location, as ``<group> <line> <file>``, one per
   line.  Each entry points to the :c:macro:`TEST_GROUP` declaration rather than
   an individual test.  Run a group with :option:`-sg`.

These formats are stable.  A group or test name never contains a space or a
``.``, and the file comes last because it may contain both, so
``^([^ ]+) ([0-9]+) (.*)$`` parses every line of :option:`-ll` and :option:`-lgl`.

Output Flags
------------

.. option:: -c

   Colorize output: green for pass, red for fail.

.. option:: -v

   Verbose: print each test name as it runs.

.. option:: -vv

   Very verbose: print internal framework state.

Plugin Flags
------------

Plugin flags begin with ``-p``. The plugin must be installed in
``main()`` to parse them.

.. option:: -p<plugin>

   Invoke the named plugin flag.  Each plugin registered in ``main()``
   receives every ``-p``-prefixed argument and may act on flags it
   recognises.

.. option:: -pjunit

   Write JUnit XML output files (requires :cpp:class:`JUnitOutputPlugin <mu::tiny::test::JUnitOutputPlugin>`).
   See :doc:`junit-output`.

.. option:: -pjunit-file=<name>

   Write the JUnit XML to ``<name>.xml`` instead of ``<package>.xml``.  The
   package given to :option:`-pjunit` still prefixes the class names, and
   without one the default package is used.  Repeating the argument keeps the
   last one, and an empty ``<name>`` is an error.

.. option:: -ptap

   Write TAP version 13 output to stdout (requires :cpp:class:`TapOutputPlugin <mu::tiny::test::TapOutputPlugin>`).
   See :doc:`tap-output`.

Exit Codes
----------

The test executable exits with:

- ``0`` if every test passed.
- ``1`` for a user error: an invalid argument, or a run that selected no test,
  for example a filter that matches nothing.
- ``2`` if any test failed.
- ``3`` if the run executed no tests and skipped at least one (see
  :c:macro:`SKIPPED_TEST`).  Pass ``3`` as the
  :cmake:prop_test:`SKIP_RETURN_CODE <cmake:prop_test:SKIP_RETURN_CODE>` property
  so CTest reports the test as skipped; ``mutiny_discover_tests`` always does
  this.  A run that executes any test is unaffected, and so is a run that fails
  or that selected no tests.  A run with ``-rs`` runs the skipped tests, so it
  does not exit with ``3``.

Filter Flags
------------

Multiple filter flags can be combined; all must match for a test to run.

Include filters (substring match by default)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. option:: -g <group>

   Run tests whose group name *contains* ``<group>``.  A qualified group name
   (``net::tcp::Socket``) is matched as written, so ``-g Socket`` selects the
   ``Socket`` group of every namespace.

.. option:: -n <name>

   Run tests whose test name *contains* ``<name>``.

.. option:: -t <group>.<name>

   Run tests whose group contains ``<group>`` **and** name contains ``<name>``.
   ``.<name>`` may be left out to match any name, as in ``-t <group>``.
   Several ``-t`` filters add up: ``-t A.x -t B.y`` runs ``A.x`` and ``B.y``,
   not ``A.y`` or ``B.x``.

Include filters (exact match)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. option:: -sg <group>

   Run tests whose group *exactly equals* ``<group>``.

.. option:: -sn <name>

   Run tests whose test name *exactly equals* ``<name>``.

.. option:: -st <group>.<name>

   Run tests where both group and name exactly equal the given values.
   ``.<name>`` may be left out to match any name, as in ``-st <group>``; this
   is how a unit from :option:`-ll` is selected.

Exclude filters (substring match)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Each exclude filter removes the tests it matches, so several can be combined
(``-xg A -xg B`` skips both groups), and an exclude filter wins over an include
filter.

.. option:: -xg <group>

   Exclude tests whose group contains ``<group>``.

.. option:: -xn <name>

   Exclude tests whose name contains ``<name>``.

.. option:: -xt <group>.<name>

   Exclude tests whose group and name both contain the respective substrings.

Exclude filters (exact match)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. option:: -xsg <group>

   Exclude tests whose group exactly equals ``<group>``.

.. option:: -xsn <name>

   Exclude tests whose name exactly equals ``<name>``.

.. option:: -xst <group>.<name>

   Exclude tests where both group and name exactly equal the given values.

Copy-paste filter
~~~~~~~~~~~~~~~~~

Verbose output (:option:`-v`) prints lines like ``TEST(Widget, CanBeSet)``.
You can paste this directly on the command line to run only that test:

.. code-block:: bash

   ./my_tests "TEST(Widget, CanBeSet)"
   ./my_tests "SKIPPED_TEST(Widget, Skipped)"

This performs an exact match on both group and name.

Execution Flags
---------------

.. option:: -b

   Run tests in reverse registration order. :c:macro:`TEST_ORDERED` tests are
   not reordered: they still run last, in level order.

.. option:: -s [seed]

   Shuffle test execution order randomly. Optional ``seed`` (integer > 0)
   makes the order reproducible; if omitted, seed is time-based and
   printed to console. :c:macro:`TEST_ORDERED` tests are not shuffled: they
   still run last, in level order.

.. option:: -r[#]

   Repeat the full test suite ``#`` times. If ``#`` is omitted, repeats
   twice. Useful for detecting order-dependent failures.

.. option:: -rs

   Run skipped tests (:c:macro:`SKIPPED_TEST`) as if they were normal tests.

.. option:: -f

   Crash on first failure instead of continuing (useful with a debugger).

.. option:: -e

   Do not rethrow unexpected exceptions as failures (catch and continue).
