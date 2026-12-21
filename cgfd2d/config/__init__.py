"""Compatibility package facade for configuration parsing."""

from .parser import load_config, parse_config, remove_comment_keys

__all__ = ["load_config", "parse_config", "remove_comment_keys"]
