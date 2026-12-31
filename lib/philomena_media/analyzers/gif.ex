defmodule PhilomenaMedia.Analyzers.Gif do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Analyzer
  alias PhilomenaMedia.Analyzers.Result

  @behaviour Analyzer

  @spec analyze(Path.t()) :: {:ok, Result.t()} | :error
  def analyze(file) do
    with {:ok, stats} <- Analyzer.mediastat(file, :mediastat) do
      %Result{
        extension: "gif",
        mime_type: "image/gif",
        animated?: stats.frames > 1,
        duration: stats.duration,
        dimensions: stats.dimensions,
        video_format: "gif",
        audio_format: nil,
        subtitle_format: nil
      }
    end
  end
end
