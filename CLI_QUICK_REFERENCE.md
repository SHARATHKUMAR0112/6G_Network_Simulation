# THz Simulation CLI - Quick Reference

## Build

```bash
# In WSL Ubuntu terminal
cd build && cmake .. && make -j$(nproc)
```

## Basic Commands

```bash
# Help
./thz_sim --help

# Version
./thz_sim --version

# Run simulation from config
./thz_sim run --config ../configs/nanoscale.json

# Run with inline parameters
./thz_sim run --nodes 20 --packet-size 512 --protocol ADAPT_1

# Batch execution
./thz_sim batch --batch ../configs/ --parallel 4

# Analyze trace file
./thz_sim analyze --analyze results/trace_abc123.txt

# Cache management
./thz_sim cache list
./thz_sim cache clear
./thz_sim cache invalidate <hash>
```

## Common Options

| Option | Description | Example |
|--------|-------------|---------|
| `--config <path>` | Load config file | `--config config.json` |
| `--nodes <N>` | Number of nodes (1-100) | `--nodes 20` |
| `--packet-size <N>` | Packet size (64-1500 bytes) | `--packet-size 512` |
| `--protocol <name>` | MAC protocol | `--protocol ADAPT_1` |
| `--modulation <name>` | Modulation scheme | `--modulation QAM_16` |
| `--seed <N>` | Random seed | `--seed 12345` |
| `--output <dir>` | Output directory | `--output ./results` |
| `--verbose` | Verbose logging | `--verbose` |
| `--parallel <N>` | Parallel threads | `--parallel 4` |

## Protocols

- `CSMA` - 0-way handshake
- `ADAPT_1` - 1-way handshake
- `CSMA_CA` - 2-way handshake
- `ADAPT_3` - 3-way handshake

## Modulation Schemes

- `BPSK` - Binary Phase Shift Keying
- `QPSK` - Quadrature Phase Shift Keying
- `PSK_8` - 8-PSK
- `QAM_16` - 16-QAM
- `QAM_64` - 64-QAM

## Exit Codes

- `0` - Success
- `1` - Configuration error
- `2` - Simulation error
- `3` - I/O error

## Examples

```bash
# Quick test
./thz_sim run --nodes 10 --duration 5 --verbose

# Reproducible experiment
./thz_sim run --config exp.json --seed 12345 --output ./exp1/

# Parameter sweep
./thz_sim batch --batch ./sweep/ --parallel 8

# Post-processing
./thz_sim analyze --analyze results/trace_*.txt --format json
```

## See Also

- Full documentation: `docs/CLI_USAGE.md`
- Build guide: `docs/BUILD.md`
- Configuration: `docs/CONFIG_MODULE.md`
