defmodule PhilomenaMedia.Analyzers.Webm do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Analyzer
  alias PhilomenaMedia.Analyzers.Result

  @behaviour Analyzer

  @spec analyze(Path.t()) :: Result.t()
  def analyze(file) do
    with {:ok, stats} <- Analyzer.mediastat(file, :mediastat) do
      {:ok,
       %Result{
         extension: "webm",
         mime_type: "video/webm",
         animated?: stats.animated?,
         duration: stats.duration,
         dimensions: stats.dimensions,
         video_format: stats.video_format,
         audio_format: stats.audio_format,
         subtitle_format: stats.subtitle_format
       }}
    end
  end
end
