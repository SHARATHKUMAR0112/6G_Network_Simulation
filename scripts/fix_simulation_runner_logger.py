#!/usr/bin/env python3
"""
Script to fix logger API calls in simulation_runner.cpp
Changes Logger::getInstance().log(LogLevel::INFO, ...) to Logger::getInstance().info(...)
"""

import re
from pathlib import Path

def fix_logger_calls(file_path):
    """Fix logger calls in simulation_runner.cpp"""
    
    with open(file_path, 'r') as f:
        content = f.read()
    
    original_content = content
    
    # Replace log(LogLevel::INFO, ...) with info(...)
    content = re.sub(
        r'util::Logger::getInstance\(\)\.log\(util::LogLevel::INFO,\s*',
        r'util::Logger::getInstance().info(',
        content
    )
    
    # Replace log(LogLevel::WARNING, ...) with warning(...)
    content = re.sub(
        r'util::Logger::getInstance\(\)\.log\(util::LogLevel::WARNING,\s*',
        r'util::Logger::getInstance().warning(',
        content
    )
    
    # Replace log(LogLevel::ERROR, ...) with error(...)
    content = re.sub(
        r'util::Logger::getInstance\(\)\.log\(util::LogLevel::ERROR,\s*',
        r'util::Logger::getInstance().error(',
        content
    )
    
    # Replace log(LogLevel::DEBUG, ...) with debug(...)
    content = re.sub(
        r'util::Logger::getInstance\(\)\.log\(util::LogLevel::DEBUG,\s*',
        r'util::Logger::getInstance().debug(',
        content
    )
    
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
    file_path = project_root / 'src/sim/simulation_runner.cpp'
    
    print("Fixing logger API calls in simulation_runner.cpp...")
    print()
    
    if file_path.exists():
        fix_logger_calls(file_path)
    else:
        print(f"⚠ File not found: {file_path}")
    
    print()
    print("Done!")

if __name__ == '__main__':
    main()
