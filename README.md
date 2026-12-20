# Wii Internet Bridge

Wii homebrew that brings a small, open network utility to the console. It initializes the Wii network interface, reports the assigned address, and provides a minimal HTTP connectivity test.

This is an independent homebrew project. It does not modify Nintendo firmware, bypass authentication, or impersonate Nintendo services.

## Status

Early prototype. The current code is intended to be a small, understandable foundation for adding a browser, downloads, update checks, or a local-network bridge.

## Requirements

- A Wii capable of running homebrew
- [devkitPro](https://devkitpro.org/) with the Wii/devkitPPC toolchains
- `libogc`
- An internet connection configured in the Wii system settings

## Build

From a devkitPro shell:

```sh
make
```

This produces `boot.dol`. Copy the project directory to `sd:/apps/wii-internet-bridge/` and launch it with the Homebrew Channel.

## Safety and scope

The software only uses the Wii's normal networking APIs. It does not include Nintendo code, keys, copyrighted assets, or circumvention functionality. Network requests should be made only to services you are authorized to use.

## License

MIT. See [LICENSE](LICENSE).

