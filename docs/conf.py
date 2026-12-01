project = "CEUI"
author = "Alessio D'Ambrosio"
copyright = "2026, Alessio D'Ambrosio"
release = version = "0.1.0"

extensions = [
    "myst_parser",
    "sphinx_design",
    "sphinx_copybutton",
    "sphinxext.opengraph",
    "sphinx_sitemap",
]

myst_enable_extensions = ["colon_fence", "fieldlist", "deflist", "attrs_inline", "attrs_block"]
myst_heading_anchors = 3

primary_domain = "c"
highlight_language = "c"
exclude_patterns = ["_build"]

html_theme = "shibuya"
html_title = "CEUI"
html_baseurl = "https://ceui-docs.alessiodam.dev/"
html_static_path = ["_static"]
html_css_files = ["ceui.css"]
html_copy_source = False
html_show_sourcelink = False
html_context = {
    "source_type": "github",
    "source_user": "alessiodam",
    "source_repo": "CEUI",
    "source_version": "main",
    "source_docs_path": "/docs/",
}
html_theme_options = {
    "accent_color": "blue",
    "dark_code": True,
    "github_url": "https://github.com/alessiodam/CEUI",
    "show_ai_links": False,
    "globaltoc_expand_depth": 1,
    "nav_links": [
        {"title": "Guide", "url": "guide/index"},
        {"title": "API", "url": "api/index"},
    ],
}

sitemap_url_scheme = "{link}"
ogp_site_url = html_baseurl
ogp_description_length = 200
ogp_social_cards = {"enable": False}
copybutton_exclude = ".linenos, .gp"
