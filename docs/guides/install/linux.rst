.. _install-guide-linux:

|linux| Installing Cahute on Linux distributions
================================================

In order to install Cahute's library and/or command-line utilities on
your :ref:`Linux distribution <feature-topic-system-linux>`, the following
methods are available.

.. _install-guide-linux-aur:

|archlinux| Installing Cahute on Archlinux and derivatives for local use and development, using the AUR
-------------------------------------------------------------------------------------------------------

The Cahute library and command-line utilities can be installed through
the following packages on the `Archlinux User Repository`_:

`cahute <cahute on AUR_>`_ (**recommended**)
    Main package based on the latest release (|version| at time of writing).

`cahute-git <cahute-git on AUR_>`_
    Alternative package based on the latest development version, i.e.
    latest commit on the ``develop`` branch of the Git repository.

Installing the components
~~~~~~~~~~~~~~~~~~~~~~~~~

You can install the library and utilities by installing either package
using your favourite pacman frontend. For example, with the ``cahute``
package:

* Using paru_::

    paru -S cahute

* Using pikaur_::

    pikaur -S cahute

Getting user access to the USB devices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. note::

    This section only applies if your distribution uses udev_.
    If you don't know if it does, it likely does.

Your user can obtain access to the connected serial and USB devices by being
a member of the ``uucp`` group. You can view the groups associated with your
user on the current session by using the ``id`` command, e.g.::

    $ id
    uid=1000(john.cahute) gid=1000(john.cahute) groups=1000(john.cahute),uucp(986),...

If ``uucp`` is not in your list of groups, you can make your user a member
of it as an additional group with the following command::

    sudo usermod -a -G uucp <your username>

For example, if your username is ``john.cahute``, the command will be the
following::

    sudo usermod -a -G uucp john.cahute

Then you must restart your session, either by rebooting your computer or
logging off then back onto the computer. You can check whether your user
has been added to the group successfully by running the ``id`` command again.

.. _install-guide-linux-aur-mingw:

|archlinux| Installing Cahute on Archlinux and derivatives for MinGW development, using the AUR
-----------------------------------------------------------------------------------------------

The Cahute library can be installed for MinGW development, i.e.
cross-development for :ref:`Win32/Win64 <feature-topic-system-win32>`
using the `MinGW-w64`_ project, through the following packages
on the `Archlinux User Repository`_:

`mingw-w64-cahute <mingw-w64-cahute on AUR_>`_ (**recommended**)
    Main package based on the latest release (|version| at time of writing).

`mingw-w64-cahute-git <mingw-w64-cahute-git on AUR_>`_
    Alternative package based on the latest development version, i.e.
    latest commit on the ``develop`` branch of the Git repository.

Installing the components
~~~~~~~~~~~~~~~~~~~~~~~~~

You can install the library and utilities by installing either package
using your favourite pacman frontend. For example, with the ``mingw-w64-cahute``
package:

* Using paru_::

    paru -S mingw-w64-cahute

* Using pikaur_::

    pikaur -S mingw-w64-cahute

.. _install-guide-linux-deb:

|debian| Installing Cahute on Debian and derivatives for local use and development, using APT
---------------------------------------------------------------------------------------------

The Cahute library and command-line utilities can be installed using APT and
Cahute's Debian repository.

Setting up the repository
~~~~~~~~~~~~~~~~~~~~~~~~~

.. note::

    If you have already set up the Cahute repository, you can skip this
    section.

First, you must ensure that you have the required utilities for the rest of
this section, by running the following commands::

    sudo apt-get update
    sudo apt-get install curl gpg

Then, you need to download the keyring used to sign the repository::

    curl -fsSL https://packages.cahute.org/cahute.asc | sudo gpg --dearmor -o /usr/share/keyrings/cahute.gpg

Finally, you can add the repository in your APT configuration::

    echo "deb [signed-by=/usr/share/keyrings/cahute.gpg] https://packages.cahute.org/pulp/content/cahute/deb stable main" | sudo tee /etc/apt/sources.list.d/cahute.list

.. note::

    You can use the nightly builds, based on the ``develop`` branch, instead
    of the release builds by replacing ``stable`` with ``nightly``::

        echo "deb [signed-by=/usr/share/keyrings/cahute.gpg] https://packages.cahute.org/pulp/content/cahute/deb nightly main" | sudo tee /etc/apt/sources.list.d/cahute.list

In order to take the new repository into account, you must force a refresh
of your local package listings::

    sudo apt-get update

Installing the components
~~~~~~~~~~~~~~~~~~~~~~~~~

You can install the library for development use by installing the
``libcahute-dev`` package:

.. parsed-literal::

    sudo apt-get install libcahute-dev

You can also install the command-line utilities using their eponymous packages,
e.g.::

    sudo apt-get install p7screen

Getting user access to the USB devices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. note::

    This section only applies if your distribution uses udev_.
    If you don't know if it does, it likely does.

Your user can obtain access to the connected serial and USB devices by being
a member of the ``dialout`` group. You can view the groups associated with your
user on the current session by using the ``id`` command, e.g.::

    $ id
    uid=1000(john.cahute) gid=1000(john.cahute) groups=1000(john.cahute),dialout(20),...

If ``dialout`` is not in your list of groups, you can make your user a member
of it as an additional group with the following command::

    sudo usermod -a -G dialout <your username>

For example, if your username is ``john.cahute``, the command will be the
following::

    sudo usermod -a -G dialout john.cahute

Then you must restart your session, either by rebooting your computer or
logging off then back onto the computer. You can check whether your user
has been added to the group successfully by running the ``id`` command again.

.. _install-guide-linux-redhat-dnf:

|redhat| Installing Cahute on RHEL and derivatives for local use and development, using DNF
-------------------------------------------------------------------------------------------

The Cahute library and command-line utilities can be installed using dnf_ and
Cahute's RPM repository.

Setting up the repository
~~~~~~~~~~~~~~~~~~~~~~~~~

.. note::

    If you have already set up the Cahute repository, you can skip this
    section.

You can add the repository by using the following command::

    sudo dnf config-manager addrepo --from-repofile=https://packages.cahute.org/pulp/content/cahute/stable/rpm/config.repo --save-filename=cahute-stable.repo

.. note::

    You can use the nightly builds, based on the ``develop`` branch, instead
    of the release builds by replacing ``stable`` with ``nightly``::

        sudo dnf config-manager addrepo --from-repofile=https://packages.cahute.org/pulp/content/cahute/nightly/rpm/config.repo --save-filename=cahute-nightly.repo

Installing the components
~~~~~~~~~~~~~~~~~~~~~~~~~

You can install the library for development use by installing the
``cahute-devel`` package::

    sudo dnf install cahute-devel

You can also install the command-line utilities using their eponymous packages,
e.g.::

    sudo dnf install p7screen

On your first time installing either package, you may have a message akin
to the following::

    Importing OpenPGP key 0x7BF407FD:
     UserID     : "Cahute Packages <security@cahute.org>"
     Fingerprint: C9B4538AEA4CDAE9850AACFF3B3B037D7BF407FD
     From       : https://packages.cahute.org/pulp/content/cahute/stable/rpm/repodata/repomd.xml.key
    Is this ok [y/N]:

This GPG key is only used for the repositories on ``packages.cahute.org``;
to continue the installation process, you must enter ``y``, then press Enter.

Getting user access to the USB devices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. note::

    This section only applies if your distribution uses udev_.
    If you don't know if it does, it likely does.

Your user can obtain access to the connected serial and USB devices by being
a member of the ``dialout`` group. You can view the groups associated with your
user on the current session by using the ``id`` command, e.g.::

    $ id
    uid=1000(john.cahute) gid=1000(john.cahute) groups=1000(john.cahute),dialout(18),...

If ``dialout`` is not in your list of groups, you can make your user a member
of it as an additional group with the following command::

    sudo usermod -a -G dialout <your username>

For example, if your username is ``john.cahute``, the command will be the
following::

    sudo usermod -a -G dialout john.cahute

Then you must restart your session, either by rebooting your computer or
logging off then back onto the computer. You can check whether your user
has been added to the group successfully by running the ``id`` command again.

.. _install-guide-linux-giteapc:

|lephe| Installing Cahute on any Linux distribution for local use and development, using GiteaPC
------------------------------------------------------------------------------------------------

Cahute and its command-line utilities are installable through GiteaPC_,
by running the following command:

.. parsed-literal::

    giteapc install cahute/cahute@\ |version|

.. warning::

    **Do not close the terminal window once the command has finished.**
    You may need information displayed in the log to continue following
    this guide.

.. note::

    By default, the logging level is set to ``warning``, and the command-line
    utilities are stripped.

    If you wish to set the default logging level to ``info`` and keep the
    debug symbols, you can set the ``debug`` configuration by using the
    following command instead of the previous one:

    .. parsed-literal::

        giteapc install cahute/cahute@\ |version|\ :debug

Within the installation logs, you may see a warning such as the following:

.. code-block:: text

    ********************************************************************

    The udev rules will be installed in the following directory:

        /home/your_user/.local/lib/udev/rules.d/

    You will need to copy them using the following command:

        sudo cp /home/your_user/.local/lib/udev/rules.d/*.rules /etc/udev/rules.d/

    Once installed, you will need to either reboot your computer,
    or run the following command for the rules to be taken into
    account:

        sudo udevadm control --reload-rules

    Then, add your user to the 'uucp' group, by running
    the following command:

        sudo usermod -a -G uucp your_user

    Finally, either reboot your computer, or log off then onto the
    computer for the new group to be taken into account.

    ********************************************************************

If this is the case, that means udev_ has been detected and support for it
in Cahute has been enabled, thus, you must follow the instructions given in
this block.

.. warning::

    Depending on your Linux distribution, the group might not be ``uucp``,
    but another value such as ``dialout``. The safest option is to copy the
    command directly!

.. _install-guide-linux-other:

|linux| Installing Cahute on other distributions
------------------------------------------------

.. note::

    This guide may not be exhaustive, and a package may exist for your
    distribution. Please check with your distribution's package registry
    and/or wiki before proceeding!

If no package exists for your distribution and/or use case, or you are to
package Cahute for your distribution, you can build the project yourself.

See :ref:`build-guide-linux` for more information.

.. _Archlinux User Repository: https://aur.archlinux.org/
.. _MinGW-w64: https://www.mingw-w64.org/
.. _cahute on AUR: https://aur.archlinux.org/packages/cahute
.. _cahute-git on AUR: https://aur.archlinux.org/packages/cahute-git
.. _mingw-w64-cahute on AUR:
    https://aur.archlinux.org/packages/mingw-w64-cahute
.. _mingw-w64-cahute-git on AUR:
    https://aur.archlinux.org/packages/mingw-w64-cahute-git
.. _p7 on AUR: https://aur.archlinux.org/packages/p7
.. _p7screen on AUR: https://aur.archlinux.org/packages/p7screen
.. _paru: https://github.com/morganamilo/paru
.. _pikaur: https://github.com/actionless/pikaur
.. _GiteaPC: https://git.planet-casio.com/Lephenixnoir/giteapc
.. _udev: https://wiki.archlinux.org/title/Udev
.. _dnf: https://en.wikipedia.org/wiki/DNF_(software)

.. |linux| image:: linux.svg
.. |debian| image:: debian.svg
.. |redhat| image:: redhat.svg
.. |archlinux| image:: arch.svg
.. |lephe| image:: lephe.png
