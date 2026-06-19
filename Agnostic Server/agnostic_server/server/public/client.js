async function sendMessage()
{
    const message =
        document.getElementById("msg").value;

    const response =
        await fetch("/echo",
        {
            method: "POST",
            body: message
        });

    const text =
        await response.text();

    console.log(text);

    document.getElementById("output")
            .innerText = text;
}