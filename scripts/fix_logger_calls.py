#!/usr/bin/env python3
"""
Script to fix logger API calls in C++ files.
Changes logger.info("message") to logger.info("Component", "message")
"""

import re
import sys
from pathlib import Path

# Component name mapping based on file location
COMPONENT_MAP = {
    'src/exec/simulation_executor.cpp': 'SimulationExecutor',
    'src/exec/result_cache.cpp': 'ResultCache',
    'src/exec/batch_executor.cpp': 'BatchExecutor',
    'src/main.cpp': 'CLI',
}

def fix_logger_calls(file_path, component_name):
    """Fix logger calls in a single file"""
    
    with open(file_path, 'r') as f:
        content = f.read()
    
    original_content = content
    
    # Pattern to match logger calls with single parameter
    # Matches: logger.info("message") or logger.info("message" + variable)
    patterns = [
        (r'logger\.info\("([^"]+)"\)', rf'logger.info("{component_name}", "\1")'),
        (r'logger\.info\(([^,\)]+)\)', rf'logger.info("{component_name}", \1)'),
        (r'logger\.warning\("([^"]+)"\)', rf'logger.warning("{component_name}", "\1")'),
        (r'logger\.warning\(([^,\)]+)\)', rf'logger.warning("{component_name}", \1)'),
        (r'logger\.error\("([^"]+)"\)', rf'logger.error("{component_name}", "\1")'),
        (r'logger\.error\(([^,\)]+)\)', rf'logger.error("{component_name}", \1)'),
        (r'logger\.debug\("([^"]+)"\)', rf'logger.debug("{component_name}", "\1")'),
        (r'logger\.debug\(([^,\)]+)\)', rf'logger.debug("{component_name}", \1)'),
    ]
    
    for pattern, replacement in patterns:
        content = re.sub(pattern, replacement, content)
    
    if content != original_content:
        with open(file_path, 'w') as f:
            f.write(content)
        print(f"✓ Fixed {file_path}")
        return True
    else:
        print(f"  No changes needed for {file_path}")
        return False

def main():
    """Main function"""
    project_root = Path(__file__).parent.parent
    
    print("Fixing logger API calls...")
    print()
    
    fixed_count = 0
    
    for file_path, component_name in COMPONENT_MAP.items():
        full_path = project_root / file_path
        if full_path.exists():
            if fix_logger_calls(full_path, component_name):
                fixed_count += 1
        else:
            print(f"⚠ File not found: {file_path}")
    
    print()
    print(f"Fixed {fixed_count} file(s)")
    print()
    
    return 0 if fixed_count > 0 else 1

if __name__ == '__main__':
    sys.exit(main())
