Name:           resmon
Version:        0.1.0
Release:        1%{?dist}
Summary:        NetSpeed & Resource Monitor for GNOME Shell
License:        GPL-3.0-or-later
URL:            https://github.com/kodinusdotid/resmon
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  cargo
BuildRequires:  gcc
Requires:       gnome-shell >= 46

# Rust binaries carry no useful debug info here (release profile is stripped)
%global debug_package %{nil}

%description
Real-time network speed, traffic history and system resource monitor
(CPU, memory, disk) as a GNOME Shell indicator. Ships the extension and
the optional resmond daemon, a per-user D-Bus session service that keeps
long-term history in SQLite.

%prep
%autosetup

%build
cargo build --release --locked --bin resmond

%install
scripts/install-files.sh %{buildroot} %{_prefix}

%files
%license %{_datadir}/licenses/resmon/LICENSE
%doc %{_docdir}/resmon/README.md
%{_bindir}/resmond
%{_datadir}/gnome-shell/extensions/resmon@projects.kodinus.id
%{_datadir}/dbus-1/services/org.resmon.Monitor.service
%{_prefix}/lib/systemd/user/resmond.service

%changelog
* Fri Dec 18 2026 Kodinus <https://www.kodinus.co.id> - 0.1.0-1
- Initial package
