return {
  {
    "folke/tokyonight.nvim",
    lazy = false,
    priority = 1000,
    opts = {
      style = "night",
      on_highlights = function(hl, c)
        -- Make folds less prominent (especially important for DiffView)
        hl.Folded = { fg = c.comment, italic = true }

        -- Make diff* transparent for DiffView file panel
        hl.diffAdded = { fg = c.git.add }
        hl.diffRemoved = { fg = c.git.delete }
        hl.diffChanged = { fg = c.git.change }

        -- Make deleted lines less prominent
        hl.DiffviewDiffDelete = { fg = c.git.delete }

        -- DiffView has a highlight for less important deleted areas, make them even dimmer
        hl.DiffviewDiffDeleteDim = { fg = c.fg_gutter }
      end,
    },
  },
}
