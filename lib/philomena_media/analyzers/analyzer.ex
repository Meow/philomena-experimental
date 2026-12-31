defmodule PhilomenaMedia.Analyzers.Analyzer do
  @moduledoc false

  alias PhilomenaMedia.Analyzers.Result
  alias PhilomenaMedia.Remote

  @doc """
  Generate a `m:PhilomenaMedia.Analyzers.Result` for file at the given path.
  """
  @callback analyze(Path.t()) :: {:ok, Result.t()} | :error

  @doc """
  Parses the output of the `svgstat` or `mediastat` utility when called for
  the given file path.
  """
  @spec mediastat(String.t(), :mediastat | :svgstat) :: {:ok, map()} | :error
  def mediastat(file, utility) do
    command =
      if utility == :svgstat do
        "svgstat"
      else
        "mediastat"
      end

    case Remote.cmd(command, [file]) do
      {output, 0} ->
        output =
          output
          |> String.trim()
          |> String.split(" ")

        {stats, formats} = Enum.split(output, 6)

        [animated, frames, width, height, num, den] =
          Enum.map(stats, &String.to_integer/1)

        [video_format, audio_format, subtitle_format] =
          Enum.map(formats, fn
            "null" -> nil
            format -> format
          end)

        {:ok,
         %{
           animated?: animated != 0,
           frames: frames,
           dimensions: {width, height},
           duration: num / den,
           video_format: video_format,
           audio_format: audio_format,
           subtitle_format: subtitle_format
         }}

      _ ->
        :error
    end
  end
end
