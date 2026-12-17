.. _Chap:Contributing:

Contributing
============

Contributions are welcome: open an issue or a discussion to see whether a feature is planned, then send a pull
request. This section is for contributors:

* :ref:`Chap:ContributionGuidelines`: what a change needs (tests, examples, performance cases,
  documentation), the code conventions, and how a pull request is reviewed.
* :ref:`Chap:TestingLocally`: building and running the unit tests, the CMake presets, the sanitizers, and
  what each test binary covers.
* :ref:`Chap:PerformanceTesting`: the performance probes, and the comparison against its base that every
  pull request carries.
* :ref:`Chap:ContinuousIntegration`: what continuous integration checks on every pull request and every
  merge, and how to run the same checks locally.

Where the work happens:

* **Contributors work in a fork.** Fork the repository, make a branch in the fork, and open the pull request from it
  into ``main`` here; do not push branches to this repository. Allow edits by maintainers, so that a small fix can be
  pushed to the pull request.
* **Maintainers** make branches in this repository. ``main`` changes only through pull requests, for everyone.

A pull request goes through the same steps whoever wrote it:

#. **Draft.** Open it as a draft, filled in from the pull request template, so that a fast tier of
   continuous integration runs on every push.
#. **Finish it as a draft.** Code, tests, examples and documentation in the same pull request; then the
   performance comparison, whose receipt is committed with it (:ref:`Chap:PerformanceTesting`).
#. **Review.** It is marked ready for review once it is finished, which runs the full continuous
   integration; a maintainer reviews it and merges it.

The automated review (``@claude review``, a comment on the pull request) runs on whoever's account the repository's
workflows are given. For a pull request from a fork it runs on the fork, with its author's own account: here it is
ignored for a pull request from a fork, even when a maintainer asks.

#. Enable Actions on the fork, and add the token of your own Claude account as the fork's secret
   ``CLAUDE_CODE_OAUTH_TOKEN`` (``claude setup-token`` prints one).
#. Keep the fork's ``main`` up to date with this repository's, and open a pull request inside the fork, from your
   branch into the fork's ``main``. Comment ``@claude review`` there; the fork's copy of the workflow runs it.
#. Fix what it finds, then open the pull request here from the same branch, and link the review from its
   description.

``Scripts/run-all-checks.sh`` runs locally nearly everything continuous integration checks, in one
command (see :ref:`Chap:ContinuousIntegration`).
