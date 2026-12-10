Registering Tests with CTest
============================

CTest (:cmake:manual:`ctest(1) <cmake:manual:ctest(1)>`) runs a test executable as a whole by default. To see each test group
(or each test) as its own CTest test, with its own result, timing and name,
register them from the list the executable prints.

With CMake 4.4 or later, use CMake's own
:cmake:command:`discover_tests <cmake:command:discover_tests>` command.  It
runs the listing command when :cmake:manual:`ctest <cmake:manual:ctest(1)>`
runs, so the list can't go stale, and it works for cross-compiled executables
because it runs the command through the target's
:cmake:prop_tgt:`CROSSCOMPILING_EMULATOR <cmake:prop_tgt:CROSSCOMPILING_EMULATOR>`
and :cmake:prop_tgt:`TEST_LAUNCHER <cmake:prop_tgt:TEST_LAUNCHER>`.  The list
flags of *mu::tiny* print one entry per line, which is the form it matches with
a regular expression.

For older CMake versions, use :cmake:command:`mutiny_discover_tests`
(:ref:`below <mutiny-discover-tests>`), which does the same with a post-build
step.

One CTest test per group
------------------------

:option:`-lgl` prints ``<group> <line> <file>`` for each group.  Run a group
with :option:`-sg`.

.. code-block:: cmake

   include(CTest)

   discover_tests(
     COMMAND my_tests
     DISCOVERY_ARGS -lgl
     DISCOVERY_MATCH "^([^ ]+) ([0-9]+) (.*)$"
     TEST_NAME "my_project::\\1"
     TEST_ARGS -sg "\\1"
     TEST_PROPERTIES DEF_SOURCE_LINE "\\3:\\2"
   )

``my_tests`` is the name of the :cmake:command:`executable <cmake:command:add_executable>`
target.  A group named
``mock::Support`` is registered as ``my_project::mock::Support``.  The same
expression parses :option:`-ll`, so only the flag and the selector differ below.
The file comes last because only it may contain spaces.

One CTest test per test
-----------------------

:option:`-ll` prints the units that can run on their own, as
``<unit> <line> <file>``.  A unit is ``<group>.<name>`` for an ordinary test and
just ``<group>`` for an ordered group, whose tests have to run together (see
:c:macro:`TEST_ORDERED`).  :option:`-st` runs either.

.. code-block:: cmake

   discover_tests(
     COMMAND my_tests
     DISCOVERY_ARGS -ll
     DISCOVERY_MATCH "^([^ ]+) ([0-9]+) (.*)$"
     TEST_NAME "my_project::\\1"
     TEST_ARGS -st "\\1"
     TEST_PROPERTIES DEF_SOURCE_LINE "\\3:\\2"
   )

Report skipped tests
--------------------

CTest reports a test that exits with the code of its
:cmake:prop_test:`SKIP_RETURN_CODE <cmake:prop_test:SKIP_RETURN_CODE>` property
as skipped instead of passed.  Pass :option:`-skip-code=\<n\>` with the
same code, and the executable exits with it when a run only skipped tests (see
:c:macro:`SKIPPED_TEST`):

.. code-block:: cmake

   discover_tests(
     COMMAND my_tests
     DISCOVERY_ARGS -ll
     DISCOVERY_MATCH "^([^ ]+) ([0-9]+) (.*)$"
     TEST_NAME "my_project::\\1"
     TEST_ARGS -skip-code=77 -st "\\1"
     TEST_PROPERTIES SKIP_RETURN_CODE 77
   )

A run that executes any test, or that fails, is unaffected.

Write JUnit reports
-------------------

With the :cpp:class:`JUnitOutputPlugin <mu::tiny::test::JUnitOutputPlugin>`
installed, give each test its own report file so parallel runs don't collide.
:option:`-pjunit=\<package\> <-pjunit>` sets the package that prefixes the class
names, and :option:`-pjunit-file=\<name\>` names the file.  Each ``::`` in
either becomes ``.``:

.. code-block:: cmake

   discover_tests(
     COMMAND my_tests
     DISCOVERY_ARGS -lgl
     DISCOVERY_MATCH "^([^ ]+) ([0-9]+) (.*)$"
     TEST_NAME "my_project::\\1"
     TEST_ARGS -pjunit=my_project "-pjunit-file=my_project::\\1" -sg "\\1"
   )

This writes ``my_project.mock.Support.xml`` with
``classname="my_project.mock.Support"`` for the group ``mock::Support``.  See
:doc:`junit-output`.

Exit codes
----------

Besides ``0`` for success, the executable exits with ``1`` for a user error (an
invalid argument, or a run that selected no tests) and ``2`` if a test failed.
CTest treats any non-zero code as a failure, and lists a test that selected
nothing, for example because it was removed since discovery, as failed.  See
:ref:`exit-codes`.

.. _mutiny-discover-tests:

``mutiny_discover_tests``
-------------------------

:cmake:command:`mutiny_discover_tests` is provided to support CMake older than
4.4 which is missing :cmake:command:`discover_tests <cmake:command:discover_tests>`.

The two differ in when and how they discover tests:

* :cmake:command:`discover_tests` runs the listing command each time
  :cmake:manual:`ctest <cmake:manual:ctest(1)>` runs, so the tests always match
  the executable, and an executable that can't be run is a :cmake:manual:`ctest <cmake:manual:ctest(1)>` error. :cmake:command:`mutiny_discover_tests` runs
  the executable once, after it is built, and writes the result to a file that
  :cmake:manual:`ctest <cmake:manual:ctest(1)>` includes. The tests are only
  refreshed when the executable is relinked, and an executable that can't be
  run fails the build.
* :cmake:command:`mutiny_discover_tests` already applies the conventions
  described above: the :option:`-skip-code` and
  :cmake:prop_test:`SKIP_RETURN_CODE <cmake:prop_test:SKIP_RETURN_CODE>` pair,
  JUnit file names, and the source location of each test. With
  :cmake:command:`discover_tests` you spell those out, as in the examples.
* When cross compiling without an
  :cmake:prop_tgt:`emulator <cmake:prop_tgt:CROSSCOMPILING_EMULATOR>`,
  :cmake:command:`mutiny_discover_tests` warns and registers a single
  :cmake:prop_test:`disabled <cmake:prop_test:DISABLED>` placeholder test, so :cmake:manual:`ctest <cmake:manual:ctest(1)>` shows that
  tests exist but were not run.

.. default-domain:: cmake

.. cmake-module:: ../cmake/mu.tiny.cmake
