.. _project-topic-legal:

Legal aspects of Cahute
=======================

This document covers legal aspects of Cahute.

License
-------

Cahute's code and documentation contents are licensed under CeCILL version 2.1
as distributed by the CEA, CNRS and Inria on `cecill.info <CeCILL_>`_.

Ownership
---------

There is **no** `contributor license agreement`_ or anything alike.

As such, contributions belong to the respective authors, who by
requesting the merging of said contributions into the main repository
(also known as "upstream"), place those under the license described above.

Contributions are defined in CeCILL_ as:

    **Contribution**: means any or all modifications, corrections,
    translations, adaptations and/or new functions integrated into the
    Software by any or all Contributors [...].

.. _project-topic-legal-use:

Using Cahute in your project
----------------------------

.. warning::

    This section is not legal advice, nor has it been written by a law
    professional. Your interpretation might be different from this one;
    the license text is the authoritative reference for any legal question
    related to Cahute's code or documentation contents.

CeCILL_ has the following definitions:

    **External Module**: means any or all Modules, not derived from the
    Software, so that this Module and the Software run in separate address
    spaces, with one calling the other when they are run.

    **Internal Module**: means any or all Module, connected to the Software so
    that they both execute in the same address space.

Based on these definitions, any project that links, statically or
dynamically\ [#cecill-dyn]_, to one of Cahute's libraries or executables counts
as using Cahute as an *Internal Module*. Otherwise, if you only invoke
Cahute's executables, you are using Cahute as an *External Module*.

Your obligations if you're using Cahute as an Internal Module
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. warning::

    The obligations below only apply if you distribute your project,
    and only towards those you distribute it to:

    * If you keep your project to yourself, they do not apply;
    * If you distribute it to a limited set of users, they apply towards
      those users only;
    * If you distribute it publicly, they apply towards everyone who
      obtains it.

If you use Cahute as an Internal Module:

* The combined work of Cahute and your project must be licensed under CeCILL_,
  `GNU GPL`_ version 2 or later, or compatible\ [#cecill-contamination]_;
* As such, if you distribute binaries, you must provide a way to obtain the
  combined work's source code.

  For Cahute specifically, if you have not modified the source code from
  upstream, you can redirect the user to the upstream repository, preferably
  to the exact tag or commit you've used;
* You must also distribute a copy of Cahute's license, as well as its warranty
  and liability notice. Distributing its ``LICENSE.txt`` as e.g.
  ``LICENSE-cahute.txt`` or equivalent fills that need.

Your obligations if you're using Cahute as an External Module
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. warning::

    Same as above, the obligations below only apply if you distribute your
    project, and only towards those you distribute it to:

    * If you keep your project to yourself, they do not apply;
    * If you distribute it to a limited set of users, they apply towards
      those users only;
    * If you distribute it publicly, they apply towards everyone who
      obtains it.

If you use Cahute as an External Module, and include Cahute in your
distribution:

* You must distribute a copy of Cahute's license, as well as its warranty
  and liability notice. Distributing its ``LICENSE.txt`` as e.g.
  ``LICENSE-cahute.txt`` or equivalent fills that need;
* If you provide binary artifacts for Cahute, you must also provide a way
  to obtain the source code of Cahute it is based upon. If you have not
  modified the source code from upstream, you can redirect the user to
  the upstream website/repository, preferably to the exact tag or commit
  you've used.

.. [#cecill-dyn] CeCILL FAQ, `Is there any relationship between library and
   module? <cecill-lib-module_>`_: "A library, whether the linkage is done
   dynamically or statically, constitutes together with the program that calls
   it an Internal Module in the definition of CeCILL".
.. [#cecill-contamination] CeCILL FAQ, `Is CeCILL the right license for my
   program? <cecill-bonne_>`_: "CeCILL is contaminating: when a software under
   CeCILL is integrated or integrates a software under a different license,
   the result of this integration must be distributed under CeCILL."

.. _CeCILL: https://www.cecill.info/licences.en.html
.. _cecill-bonne: https://cecill.info/faq.en.html#bonne
.. _cecill-lib-module: https://cecill.info/faq.en.html#lib-module

.. _GNU GPL: https://www.gnu.org/licenses/old-licenses/gpl-2.0.en.html
.. _Contributor license agreement:
    https://en.wikipedia.org/wiki/Contributor_license_agreement
