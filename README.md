# mle-parts API pages

This branch holds the GitHub Pages site of the mle-parts public API: an HTML reference, the Unix manual pages in `man/` and `parts-man-pages.tar.gz`. There is one reference for the runtime, rehearsal and inventor flavors; where they differ, the class or member says so. Don't edit the generated files. To generate them again, with a checkout of the `master` branch:

```sh
doxygen/generate.sh /path/to/mle-parts
```

The overview page is `doxygen/overview.md` and the headers are listed in `doxygen/Doxyfile`. Declarations inside `MLE_REHEARSAL` blocks are marked by `doxygen/flavor-filter.py`; other differences between the flavors are described in `doxygen/flavors.dox`. The overview of the man pages is written by hand in `doxygen/mle-parts.3`. The pages were generated with Doxygen 1.9.8.
